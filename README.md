# Normil Yapı Sistemleri web sitesi

Astro ile kurulur, Hostinger'da `normil.com.tr` adresinde yayınlanır. GitHub Pages adresi deneme kopyasıdır. Sunucu ve veritabanı yoktur.

| Ne | Nerede |
| --- | --- |
| Projeler, sistemler, sayfa metinleri | `src/icerik/` |
| Firma bilgileri, belgeler, müşteri logoları | `src/icerik/ayarlar.json` |
| Fotoğraflar | `src/gorseller/` |
| Renk, yazı ve düzen | `src/stil/site.css` (renkler en üstte) |
| Sayfa şablonları | `src/gorunumler/`, `src/parcalar/` |
| Düğme ve etiket yazıları | `src/lib/metin.js` |
| Yönetim paneli | `/panel/` (alanları: `src/pages/panel/config.yml.js`) |

## Bilgisayarda çalıştırma

    npm install
    npm run dev

Yayından önce denetim: `npm run build && npm test`

## Yayın

`main` dalına giden her değişiklik `.github/workflows/yayin.yml` ile kendiliğinden kurulur, denetlenir ve yayınlanır. Panelde kaydetmek de aynı işi yapar. Kurulan site `hostinger` dalına konur; Hostinger bu dalı yayınlar. Alan adı Türkticaret'te, e-posta Google'dadır (MX kayıtlarına dokunmayın).

`ayarlar.json` içindeki `yayinda` kapalıyken site Google'a kapalıdır ve deneme şeridi görünür. GitHub Pages kopyası her zaman kapalıdır.

Boş bırakılan bölümler (belgeler, müşteri logoları, yorumlar, fabrika, teknik bilgiler, katalog, işveren, m²) sitede görünmez; doldurulunca kendiliğinden çıkar.
