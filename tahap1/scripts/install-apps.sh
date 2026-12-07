#!/bin/bash
set -e

apt update
apt install -y \
  wireshark \
  nmap \
  tcpdump \
  iperf3 \
  traceroute \
  mtr-tiny \
  net-tools \
  dnsutils \
  curl \
  whois
