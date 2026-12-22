// Kurulan siteyi denetler: kırık bağlantı, eksik dosya, çift kimlik, başlık ve açıklama.
import { existsSync, readdirSync, readFileSync, statSync } from 'node:fs';
const D = process.env.DIST || 'dist', taban = (process.env.BASE_PATH || '').replace(/\/$/, ''), hata = [];
const html = readdirSync(D, { recursive: true }).map(String).filter((f) => f.endsWith('.html') && !f.startsWith('panel'));
const coz = (s) => s.replace(/&amp;/g, '&').replace(/&#38;/g, '&').replace(/&quot;/g, '"').replace(/&#39;/g, "'");
const oku = new Map(html.map((f) => [f, readFileSync(`${D}/${f}`, 'utf8')])), baslik = new Map(); let n = 0;
const dosya = (y) => { const p = y.replace(/^\//, '').replace(/\/$/, ''); if (p && existsSync(`${D}/${p}`) && statSync(`${D}/${p}`).isFile()) return p; const i = p ? `${p}/index.html` : 'index.html'; return existsSync(`${D}/${i}`) ? i : null; };
for (const [f, t] of oku) {
  const url = [...t.matchAll(/(?:href|src|data-src)="([^"]+)"/g)].map((m) => m[1]).concat([...t.matchAll(/srcset="([^"]+)"/g)].flatMap((m) => m[1].split(',').map((x) => x.trim().split(' ')[0])));
  for (const h of url.map(coz)) {
    if (/^(https?:|mailto:|tel:|data:)/.test(h)) continue; n++;
    if (!h.startsWith('#') && taban && h !== taban && !h.startsWith(taban + '/')) { hata.push(`${f}: taban yolu eksik ${h}`); continue; }
    const [yol, cap] = h.split('#'), hedef = yol ? dosya(decodeURI(yol.split('?')[0].slice(taban.length))) : f;
    if (!hedef) hata.push(`${f}: kırık ${h}`); else if (cap && !oku.get(hedef)?.includes(`id="${cap}"`)) hata.push(`${f}: bölüm yok ${h}`);
  }
  const id = [...t.matchAll(/ id="([^"]+)"/g)].map((m) => m[1]); if (new Set(id).size !== id.length) hata.push(`${f}: çift id`);
  if ((t.match(/<h1/g) || []).length !== 1) hata.push(`${f}: h1 sayısı`);
  const d = coz(t.match(/name="description" content="([^"]*)/)?.[1] ?? ''); if (!d || d.length > 155) hata.push(`${f}: açıklama ${d.length}`);
  if (!/property="og:image" content="https?:/.test(t)) hata.push(`${f}: paylaşım görseli`);
  if (/undefined|\[object|NaN/.test(t.replace(/<script[\s\S]*?<\/script>/g, ''))) hata.push(`${f}: boş veri`);
  if (/<img(?![^>]*\balt)/.test(t)) hata.push(`${f}: alt yok`);
  const b = (f.startsWith('en') ? 'en:' : 'tr:') + t.match(/<title>(.*?)<\/title>/)[1]; if (baslik.has(b)) hata.push(`${f}: aynı başlık ${baslik.get(b)}`); baslik.set(b, f);
}
JSON.parse(readFileSync(`${D}/panel/config.yml`, 'utf8'));
console.log(`${html.length} sayfa, ${n} bağlantı denetlendi, ${hata.length} sorun`);
if (hata.length) { console.error(hata.slice(0, 40).join('\n')); process.exit(1); }
