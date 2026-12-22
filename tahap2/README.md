# Tahap 2: Router/Firewall Mini (Buildroot)

Implementasi **Olympus Router Mini** (x86_64) berbasis Buildroot 2024.02.9 untuk proyek Sistem Operasi **Kelompok 5 (IK25A)**.

- **Token Kelompok:** `Kelompok5-IK25A-005`
- **Kernel:** Linux 6.1.44
- **Init System:** BusyBox init (`/sbin/init`)
- **Paket Router:** `nftables`, `dnsmasq`, `dropbear`
- **Modifikasi Kernel (B1):** Modul `olympus_pktstat` (`/proc/olympus_stats`) & program uji `test_pktstat`

## Struktur Direktori (`BR2_EXTERNAL`)
- `Config.in`, `external.desc`, `external.mk` — Metadata `BR2_EXTERNAL` untuk Buildroot.
- `configs/olympus_x86_64_defconfig` — Konfigurasi defconfig kustom kelompok.
- `overlay/` — Kustomisasi rootfs (`hostname`, banner `issue` bermuatan token, skrip init `S99olympus-router`).
- `package/olympus-pktstat-mod/` — Kode sumber & konfigurasi build modul kernel `olympus_pktstat.ko`.
- `package/olympus-pktstat-test/` — Kode sumber & konfigurasi build program uji `test_pktstat`.
- `users_table.txt` — Konfigurasi akun pengguna non-root (`olympus`).
- `run.sh` — Skrip peluncur QEMU satu perintah.

## Cara Build dari Nol
1. Pasang dependensi build di host Ubuntu (RAM min. 8 GB, ruang disk min. 50 GB):
   ```bash
   sudo apt update
   sudo apt install -y build-essential gcc g++ make patch gzip bzip2 perl tar cpio unzip rsync file bc wget python3 git libncurses-dev qemu-system-x86

