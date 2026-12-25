#!/bin/sh
udisksctl loop-setup -f ../boot.img
udisksctl mount -b /dev/loop0
cp *.286 /run/media/$USER/disk/
cp *.rle /run/media/$USER/disk/
udisksctl unmount -b /dev/loop0
udisksctl loop-delete -b /dev/loop0
