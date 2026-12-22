// Katmanlardan gürültüyü temizler, profil rengini uygular, resme çevirir.
// kullanım: node resim.mjs <katman> <en> <boy> <gunduz|gece> <renk> <cikis.webp> [kalite] [temizlik adımı]
import { createRequire } from 'node:module'; import { readFileSync } from 'node:fs';
const sharp = createRequire(import.meta.url)('sharp');
const [, , dosya, en, boy, zaman, renkler, cikis, kalite = 86, adim = 4] = process.argv, W = +en, H = +boy;
const RENK = { antrasit: [.040, .046, .056], gri: [.40, .415, .44], bronz: [.150, .088, .050], beyaz: [.76, .77, .77] };
const b = readFileSync(dosya), f = new Float32Array(b.buffer.slice(b.byteOffset, b.byteOffset + b.length));
// kenar koruyan à-trous süzgeç: albedo ve yüzey yönü değişen yerde durur
let k = Array.from({ length: 9 }, (_, c) => { const a = new Float32Array(W * H); for (let i = 0; i < W * H; i++) a[i] = f[i * 15 + c]; return a; });
const parlak = (k) => { const g = new Float32Array(W * H), o = new Float32Array(W * H); for (let i = 0; i < W * H; i++) g[i] = Math.log(.03 + k[0][i] + k[1][i] + (k[3][i] + k[4][i]) * .4); for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) { let t = 0, n = 0; for (let v = -1; v <= 1; v++) for (let u = -1; u <= 1; u++) { const X = x + u, Y = y + v; if (X < 0 || Y < 0 || X >= W || Y >= H) continue; const w = u || v ? 1 : 2; t += g[Y * W + X] * w; n += w; } o[y * W + x] = t / n; } return o; };
const ag = [1 / 16, 1 / 4, 3 / 8, 1 / 4, 1 / 16];
for (let s = 0; s < +adim; s++) { const lp = parlak(k), st = 1 << s, y2 = k.map(() => new Float32Array(W * H)), sg = (zaman === 'gece' ? .22 : .16) / (1 + s * .8);
  for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) { const i = y * W + x, p = i * 15, t = new Float64Array(9); let w = 0; const l = lp[i];
    for (let v = -2; v <= 2; v++) { const yy = y + v * st; if (yy < 0 || yy >= H) continue; for (let u = -2; u <= 2; u++) { const xx = x + u * st; if (xx < 0 || xx >= W) continue; const j = yy * W + xx, q = j * 15; let da = 0, dn = 0; for (let c = 0; c < 3; c++) { da += (f[p + 9 + c] - f[q + 9 + c]) ** 2; dn += (f[p + 12 + c] - f[q + 12 + c]) ** 2; } const dl = l - lp[j]; const g = ag[u + 2] * ag[v + 2] * Math.exp(-da / .003 - dn / .05 - dl * dl / (sg * sg)); w += g; for (let c = 0; c < 9; c++) t[c] += g * k[c][j]; } }
    for (let c = 0; c < 9; c++) y2[c][i] = t[c] / w; } k = y2; }
const poz = zaman === 'gece' ? 1.75 : .82, egri = (x) => { x = Math.max(0, x * poz); return Math.min(1, (x * (2.51 * x * .6 + .03 * .6)) / (x * .6 * (2.43 * x * .6 + .59) / .6 + .14)); };
for (const r of renkler.split(',')) { const c = RENK[r], o = Buffer.alloc(W * H * 3); for (let i = 0; i < W * H; i++) for (let j = 0; j < 3; j++) { const x = egri(k[j][i] + k[3 + j][i] * c[j] + k[6 + j][i] * c[j] * c[j]); o[i * 3 + j] = Math.min(255, 255 * (x <= .0031308 ? 12.92 * x : 1.055 * x ** (1 / 2.4) - .055) + Math.random()); }
  await sharp(o, { raw: { width: W, height: H, channels: 3 } }).sharpen({ sigma: .6, m1: .4, m2: 1 }).toFormat(cikis.split('.').pop(), { quality: +kalite }).toFile(cikis.replace('%', r)); }
