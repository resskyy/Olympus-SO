#!/bin/bash
# first-login.sh
# Menampilkan pesan sambutan satu kali saat login pertama.
# Penanda disimpan di $HOME/.first_login_done; hapus file itu untuk menampilkan ulang.

FLAG="$HOME/.first_login_done"

# Sudah pernah tampil: keluar
[ -f "$FLAG" ] && exit 0

# Lewati jika terminal tidak tersedia
command -v xfce4-terminal >/dev/null 2>&1 || exit 0

# Tandai lebih dulu agar sambutan tidak berulang walau terminal ditutup paksa
touch "$FLAG"

xfce4-terminal --hold -e "bash -c 'echo Selamat datang di Olympus!; uname -a; echo Konfigurasi awal berhasil dijalankan.'"
