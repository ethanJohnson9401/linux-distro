#!/usr/bin/env python3
"""Capture a QEMU HMP screen dump and reject empty or blank PPM images."""

from __future__ import annotations

import argparse
import pathlib
import socket
import sys
import tempfile
import threading
import time
import unittest


def parse_ppm(data: bytes) -> tuple[int, int, bytes]:
    """Parse a binary P6 PPM image, retaining raster bytes without copying."""
    offset = 0

    def token() -> bytes:
        nonlocal offset
        while offset < len(data):
            if data[offset] in b" \t\r\n\v\f":
                offset += 1
            elif data[offset] == ord("#"):
                newline = data.find(b"\n", offset)
                offset = len(data) if newline < 0 else newline + 1
            else:
                break
        start = offset
        while offset < len(data) and data[offset] not in b" \t\r\n\v\f#":
            offset += 1
        value = data[start:offset]
        if not value or offset >= len(data):
            raise ValueError("incomplete PPM header")
        if data[offset] == ord("\r") and offset + 1 < len(data) and data[offset + 1] == ord("\n"):
            offset += 2
        else:
            offset += 1
        return value

    if token() != b"P6":
        raise ValueError("QEMU screen dump is not a binary P6 PPM image")
    try:
        width = int(token())
        height = int(token())
        maximum = int(token())
    except ValueError as error:
        raise ValueError("PPM dimensions or color range are malformed") from error
    if width <= 0 or height <= 0 or maximum != 255:
        raise ValueError("PPM dimensions must be positive and color range must be 255")
    raster = data[offset:]
    if len(raster) != width * height * 3:
        raise ValueError("PPM raster length does not match its dimensions")
    return width, height, raster


def validate_ppm(data: bytes) -> tuple[int, int, int]:
    width, height, raster = parse_ppm(data)
    pixel_count = width * height
    stride = max(1, pixel_count // 4096)
    colors: set[bytes] = set()
    for pixel in range(0, pixel_count, stride):
        color = raster[pixel * 3 : pixel * 3 + 3]
        if color != b"\0\0\0":
            colors.add(color)
    if len(colors) < 4:
        raise ValueError("QEMU screen dump appears blank or has too little visible content")
    return width, height, len(colors)


def capture_screen(monitor_path: pathlib.Path, output_path: pathlib.Path) -> None:
    monitor_path = monitor_path.resolve()
    output_path = output_path.resolve()
    output_path.parent.mkdir(parents=True, exist_ok=True)
    deadline = time.monotonic() + 15
    connection = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    connection.settimeout(2)
    try:
        while True:
            try:
                connection.connect(str(monitor_path))
                break
            except OSError:
                if time.monotonic() >= deadline:
                    raise RuntimeError("could not connect to the QEMU monitor")
                time.sleep(0.1)
        try:
            connection.recv(4096)  # Consume the HMP greeting and initial prompt.
        except TimeoutError:
            pass
        connection.sendall(f"screendump {output_path}\n".encode("utf-8"))
        response = bytearray()
        response_deadline = time.monotonic() + 10
        while b"(qemu)" not in response and time.monotonic() < response_deadline:
            try:
                chunk = connection.recv(4096)
            except TimeoutError:
                continue
            if not chunk:
                break
            response.extend(chunk)
    finally:
        connection.close()

    if not output_path.is_file():
        monitor_response = response.decode("utf-8", errors="replace").strip()
        detail = monitor_response[-500:] if monitor_response else "no monitor response"
        raise RuntimeError(
            "QEMU monitor did not create the requested screen dump; "
            f"monitor response: {detail}"
        )
    width, height, colors = validate_ppm(output_path.read_bytes())
    print(f"Captured nonblank QEMU display: {width}x{height}, {colors} sampled colors")


class PpmValidationTests(unittest.TestCase):
    def test_valid_nonblank_image(self) -> None:
        image = b"P6\n2 2\n255\n" + bytes(
            [255, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255]
        )
        self.assertEqual(validate_ppm(image), (2, 2, 4))

    def test_rejects_truncated_raster(self) -> None:
        with self.assertRaisesRegex(ValueError, "raster length"):
            validate_ppm(b"P6\n2 2\n255\n\0\0\0")

    def test_rejects_blank_image(self) -> None:
        with self.assertRaisesRegex(ValueError, "appears blank"):
            validate_ppm(b"P6\n2 2\n255\n" + b"\0" * 12)

    def test_rejects_non_binary_ppm(self) -> None:
        with self.assertRaisesRegex(ValueError, "binary P6"):
            validate_ppm(b"P3\n1 1\n255\n0 0 0\n")

    def test_capture_screen_uses_monitor_and_validates_dump(self) -> None:
        with tempfile.TemporaryDirectory(prefix="forma-screen-test-") as directory:
            root = pathlib.Path(directory)
            monitor_path = root / "monitor.sock"
            output_path = root / "capture.ppm"
            server = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
            server.bind(str(monitor_path))
            server.listen(1)
            failures: list[str] = []

            def serve_monitor() -> None:
                try:
                    connection, _ = server.accept()
                    with connection:
                        connection.sendall(b"QEMU monitor\n(qemu) ")
                        command = bytearray()
                        while not command.endswith(b"\n"):
                            command.extend(connection.recv(4096))
                        command_text = command.decode().strip()
                        if not command_text.startswith("screendump "):
                            failures.append(f"unexpected monitor command: {command_text}")
                        destination = pathlib.Path(command_text.split(" ", 1)[1])
                        destination.write_bytes(
                            b"P6\n2 2\n255\n"
                            + bytes([255, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255])
                        )
                        connection.sendall(b"wrote screen\n(qemu) ")
                except OSError as error:
                    failures.append(str(error))
                finally:
                    server.close()

            thread = threading.Thread(target=serve_monitor, daemon=True)
            thread.start()
            capture_screen(monitor_path, output_path)
            thread.join(timeout=2)
            self.assertFalse(thread.is_alive(), "mock monitor did not finish")
            self.assertEqual(failures, [])
            self.assertTrue(output_path.is_file())


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--self-test", action="store_true")
    group.add_argument("--capture", type=pathlib.Path, metavar="MONITOR_SOCKET")
    parser.add_argument("--output", type=pathlib.Path, default=pathlib.Path("screen.ppm"))
    args = parser.parse_args()
    if args.self_test:
        suite = unittest.defaultTestLoader.loadTestsFromTestCase(PpmValidationTests)
        result = unittest.TextTestRunner(verbosity=2).run(suite)
        return 0 if result.wasSuccessful() else 1
    try:
        capture_screen(args.capture, args.output)
    except (OSError, RuntimeError, ValueError) as error:
        print(f"QEMU screen capture failed: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
