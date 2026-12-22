#!/bin/bash
# "Cepheyi deneyin" görsellerini yeniden üretir (yaklaşık 20 dakika). Çalıştırma: bash araclar/cephe/ciz.sh
# Kamera ya da bina ölçüsü değişirse src/parcalar/cephe-montaj.js içindeki sayılar da değişmeli.
set -e; cd "$(dirname "$0")"; G=$(mktemp -d); H=../../src/gorseller/cephe; clang++ -std=c++17 -O3 -ffast-math -march=native cephe.cpp -o "$G/cephe"
for s in silikon kapakli kompozit mesh iskelet; do for z in gunduz gece; do
  nice "$G/cephe" $s $z 1920 1080 $([ $z = gece ] && echo 160 || echo 112) "$G/k.bin" 11
  if [ $s = iskelet ]; then node resim.mjs "$G/k.bin" 1920 1080 $z antrasit "$H/iskelet-$z.webp" 84 3; else node resim.mjs "$G/k.bin" 1920 1080 $z antrasit,gri,bronz,beyaz "$H/$s-%-$z.webp" 84 3; fi
done; done
node maske.mjs "$G/k.bin.maske" 1920 1080 "$H/maske.webp"; rm -r "$G"
