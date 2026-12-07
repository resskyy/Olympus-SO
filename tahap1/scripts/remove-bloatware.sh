#!/bin/bash
set -e

apt purge -y \
  libreoffice* \
  thunderbird* \
  rhythmbox* \
  aisleriot \
  gnome-mahjongg \
  gnome-mines \
  gnome-sudoku \
  transmission-gtk \
  cheese \
  totem

apt autoremove --purge -y
apt clean
