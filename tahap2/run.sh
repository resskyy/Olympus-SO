#!/bin/bash
BUILDROOT_DIR="${1:-$HOME/buildroot-olympus/buildroot-2024.02.9}"

qemu-system-x86_64 \
  -M pc \
  -kernel "$BUILDROOT_DIR/output/images/bzImage" \
  -drive file="$BUILDROOT_DIR/output/images/rootfs.ext2,if=virtio,format=raw" \
  -append "rootwait root=/dev/vda console=tty1 console=ttyS0" \
  -net nic,model=virtio \
  -net user \
  -nographic
