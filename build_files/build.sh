#!/bin/bash

set -ouex pipefail

# Copy the contents of system_files/ of the git repo to /
cp -avf "/ctx/system_files"/. /

### Install packages

# Follow Fedora's maintained KDE environment group, then explicitly select
# Fedora 44's Plasma Login Manager and core desktop applications.
dnf -y group install kde-desktop-environment
dnf -y install \
    dolphin \
    konsole \
    plasma-login-manager \
    plasma-nm \
    plasma-pa \
    kcm-plasmalogin \
    xdg-desktop-portal-kde

# The immutable image owns these services and boots directly to the desktop.
systemctl enable NetworkManager.service
systemctl enable --force plasmalogin.service
systemctl set-default graphical.target

dnf clean all
