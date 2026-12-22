// Öndeki ağaçların maskesini saydam görsele çevirir. kullanım: node maske.mjs <maske> <en> <boy> <cikis.webp>
import sharp from 'sharp'; import { readFileSync } from 'node:fs';
const [, , dosya, en, boy, cikis] = process.argv, m = readFileSync(dosya), o = Buffer.alloc(m.length * 4); m.forEach((x, i) => { o[i * 4 + 3] = x; });
await sharp(o, { raw: { width: +en, height: +boy, channels: 4 } }).webp({ quality: 60, alphaQuality: 90 }).toFile(cikis);
