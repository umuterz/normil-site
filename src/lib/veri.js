import ayarlar from '../icerik/ayarlar.json';
import { YOL } from './metin.js';
const topla = (g) => Object.values(g).map((m) => m.default);
const sira = (a, b) => b.bitis - a.bitis || b.baslangic - a.baslangic || a.ad.tr.localeCompare(b.ad.tr, 'tr');
export { ayarlar };
// GitHub Pages adresi deneme kopyasıdır: Google'a hep kapalı kalır.
export const acik = ayarlar.yayinda && !/github\.io/.test(import.meta.env.SITE ?? '');
export const projeler = topla(import.meta.glob('../icerik/projeler/*.json', { eager: true })).filter((p) => p.yayinda && p.fotograflar?.length).sort(sira);
export const sistemler = topla(import.meta.glob('../icerik/sistemler/*.json', { eager: true })).filter((s) => s.yayinda && s.fotograflar?.length).sort((a, b) => a.sira - b.sira);
export const sayfalar = Object.fromEntries(Object.entries(import.meta.glob('../icerik/sayfalar/*.json', { eager: true })).map(([y, m]) => [y.match(/(\w+)\.json$/)[1], m.default]));
const gorseller = import.meta.glob('../gorseller/**/*.{webp,jpg,jpeg,png,avif,JPG,JPEG,PNG}', { eager: true });
export function gorsel(yol) {
  const m = gorseller['..' + String(yol).replace(/^\/?src/, '')];
  if (!m) throw new Error(`Görsel bulunamadı: ${yol}`);
  return m.default;
}
const taban = import.meta.env.BASE_URL.replace(/\/$/, '');
// Sayfa adresleri / ile biter; GitHub Pages böylece fazladan yönlendirme yapmaz.
export const u = (yol = '') => { const y = String(yol).replace(/^\//, ''); return `${taban}/${y}${y && !y.endsWith('/') && !/\.\w+$/.test(y) ? '/' : ''}`; };
export const sayfaYolu = (dil, ad, adres) => YOL[dil][ad] + (adres ? `/${adres}` : '');
export const tel = (t) => { const r = t.replace(/\D/g, ''); return '+' + (r.startsWith('90') ? r : '90' + r.replace(/^0/, '')); };
export const waLink = (metin) => `https://wa.me/${tel(ayarlar.whatsapp).slice(1)}?text=${encodeURIComponent(metin)}`;
// Google açık adresi bulamadığı için koordinat kullanılır; boşsa adresle aranır.
const nokta = ayarlar.harita_konumu || ayarlar.adres;
export const harita = `https://www.google.com/maps/dir/?api=1&destination=${encodeURIComponent(nokta)}`;
export const haritaGomme = (dil) => `https://www.google.com/maps?q=${encodeURIComponent(ayarlar.harita_konumu ? `${nokta} (Normil Yapı Sistemleri)` : nokta)}&hl=${dil}&z=16&output=embed`;
export const yillar = (p) => (p.baslangic === p.bitis ? `${p.bitis}` : `${p.baslangic}–${p.bitis}`);
export const yer = (p, dil) => [p.ilce, p.sehir[dil]].filter(Boolean).join(', ');
// Kapak: varsa gerçek fotoğraf, yoksa ilk görsel
export const kapak = (p) => p.fotograflar.find((f) => !f.gorsellestirme) ?? p.fotograflar[0];
export const kisalt = (d, n = 155) => {
  if (d.length <= n) return d;
  const ilk = d.split(/(?<=[.!?])\s/)[0];
  return ilk.length >= 70 && ilk.length <= n ? ilk : d.slice(0, n - 1).replace(/[\s,;:]+\S*$/, '') + '…';
};
