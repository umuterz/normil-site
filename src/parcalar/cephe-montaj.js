// Cephe montaj animasyonu: panellerin ekrandaki yeri, görselleri üreten araçla (araclar/cephe) aynı kameradan hesaplanır.
// Kamera ya da bina ölçüsü orada değişirse buradaki sayılar da değişmeli.
const KAMERA = [15, 1.9, 26], TX = 0.8, KAYMA = [-0.15, 0.345], KAT = 5, ALT = 4.8, KATH = 3.7, MODUL = 1.5, UST = ALT + KAT * KATH;
const sinirla = (x) => Math.min(1, Math.max(0, x)), yavasla = (x) => 1 - (1 - x) ** 3, hizlan = (x) => x * x;
const ekran = ([x, y, z], W, H) => { // dünyadaki nokta → görseldeki piksel
  const a = x - KAMERA[0], b = y - KAMERA[1], c = z - KAMERA[2], der = -0.6 * a - 0.8 * c;
  return [((0.8 * a - 0.6 * c) / der - KAYMA[0]) / TX * W / 2 + W / 2, H / 2 - (b / der - KAYMA[1]) / (TX * H / W) * H / 2];
};
const SATIR = [[3.93, ALT], ...Array.from({ length: KAT }, (_, k) => [ALT + k * KATH, ALT + (k + 1) * KATH]), [UST, UST + 1.25]];
function paneller(W, H) {
  const p = [];
  for (const [yuz, adet] of [[0, 14], [1, 10]]) for (let i = adet - 1; i >= 0; i--) SATIR.forEach(([y0, y1], satir) => {
    const s0 = i * MODUL, s1 = (i + 1) * MODUL + (i === adet - 1 ? 0.75 : 0);
    const nokta = (s, y, d, h) => ekran(yuz ? [d, y + h, -s] : [-s, y + h, d], W, H);
    const kose = (d = 0, h = 0) => [nokta(s0, y0, d, h), nokta(s1, y0, d, h), nokta(s1, y1, d, h), nokta(s0, y1, d, h)];
    const k = kose(), xs = k.map((q) => q[0]), ys = k.map((q) => q[1]), x = Math.floor(Math.min(...xs)) - 2, y = Math.floor(Math.min(...ys)) - 2;
    p.push({ i, satir, kose, k, kutu: [x, y, Math.min(W, Math.ceil(Math.max(...xs)) + 2) - x, Math.min(H, Math.ceil(Math.max(...ys)) + 2) - y], sans: Math.abs(Math.sin(i * 12.9 + satir * 78.2 + yuz * 37.7) * 43758.5) % 1 });
  });
  return p;
}
const cizgi = (c, k, pay = 0) => { // çokgen; pay: komşu panelle arada saç teli kadar boşluk kalmasın
  const mx = (k[0][0] + k[2][0]) / 2, my = (k[0][1] + k[2][1]) / 2;
  k.forEach(([x, y], i) => c[i ? 'lineTo' : 'moveTo'](x + Math.sign(x - mx) * pay, y + Math.sign(y - my) * pay)); c.closePath();
};
const tuval = (W, H) => { const t = document.createElement('canvas'); t.width = W; t.height = H; return t; };

export function montaj(canvas, W, H) {
  canvas.width = W; canvas.height = H;
  const c = canvas.getContext('2d'), taban = tuval(W, H), t = taban.getContext('2d'), on = tuval(W, H), o = on.getContext('2d'), P = paneller(W, H);
  let sira = 0;
  const disari = (x) => { x.beginPath(); x.rect(0, 0, W, H); P.forEach((p) => cizgi(x, p.k)); };
  const yapistir = (x, r, p, saydam = 1) => { x.save(); x.globalAlpha = saydam; x.beginPath(); cizgi(x, p.k, 0.8); x.clip(); x.drawImage(r, ...p.kutu, ...p.kutu); x.restore(); };
  const ucur = (r, p, d, h, saydam) => {
    const [a, b, , e] = p.k, [A, B, , E] = p.kose(d, h), x1 = b[0] - a[0], y1 = b[1] - a[1], x2 = e[0] - a[0], y2 = e[1] - a[1], det = x1 * y2 - x2 * y1;
    const m = (i) => { const u = B[i] - A[i], v = E[i] - A[i]; return [(u * y2 - v * y1) / det, (v * x1 - u * x2) / det]; }, [m11, m21] = m(0), [m12, m22] = m(1);
    c.save(); c.globalAlpha = saydam; c.setTransform(m11, m12, m21, m22, A[0] - m11 * a[0] - m21 * a[1], A[1] - m12 * a[0] - m22 * a[1]);
    c.beginPath(); cizgi(c, p.k); c.clip(); c.drawImage(r, ...p.kutu, ...p.kutu); c.restore();
  };
  // Panellerin dışındaki her şey (gökyüzü, zemin, giriş katı) yavaşça yeni görsele döner
  const cevre = (yeni, saydam) => { if (saydam <= 0) return; c.save(); disari(c); c.clip('evenodd'); c.globalAlpha = saydam; c.drawImage(yeni, 0, 0); c.restore(); };

  return {
    koy(r) { sira++; c.globalAlpha = 1; c.drawImage(r, 0, 0); },
    // tur: 'kur' iskeletten kurar · 'sistem' eskiyi söker, yeniyi takar · 'renk' panelleri tek tek yeniler · 'zaman' ışıkları tek tek yakar
    oynat(tur, yeni, iskelet, maske) {
      const no = ++sira, eski = tuval(W, H); eski.getContext('2d').drawImage(canvas, 0, 0); t.drawImage(eski, 0, 0);
      o.globalCompositeOperation = 'source-over'; o.clearRect(0, 0, W, H); o.drawImage(yeni, 0, 0); o.globalCompositeOperation = 'destination-in'; o.drawImage(maske, 0, 0, W, H);
      const sok = tur === 'sistem', tak = sok ? 700 : tur === 'kur' ? 150 : 0;
      const plan = P.map((p) => ({ p, durum: 0,
        cik: sok ? (6 - p.satir) * 60 + p.i * 26 : -1,
        gir: tur === 'renk' ? p.i * 62 + p.satir * 34 : tur === 'zaman' ? 250 + p.sans * 1200 : tak + p.satir * 270 + p.i * 85 + p.sans * 60,
        sure: tur === 'renk' ? 460 : tur === 'zaman' ? 260 : 720 }));
      const bitis = Math.max(...plan.map((x) => x.gir + x.sure)), [cevreBas, cevreSure] = tur === 'zaman' ? [0, 1300] : [bitis - 900, 850];
      return new Promise((bitti) => {
        let bas;
        const kare = (an) => {
          if (no !== sira) return bitti(false);
          bas ??= an; const z = an - bas, havada = [];
          for (const x of plan) {
            if (x.durum === 0 && sok && z >= x.cik) { yapistir(t, iskelet, x.p); x.durum = 1; }
            if (x.durum < 3 && z >= x.gir + x.sure) { yapistir(t, yeni, x.p); x.durum = 3; }
            if (sok && x.durum === 1 && z < x.cik + 420) { const q = (z - x.cik) / 420; havada.push([eski, x.p, hizlan(q) * 3.2, -hizlan(q) * 1.1, 1 - q ** 3]); }
            if (x.durum < 3 && z >= x.gir) { const q = sinirla((z - x.gir) / x.sure), e = yavasla(q), uzak = tur === 'renk' ? 1.3 : 6; havada.push(tur === 'zaman' ? [yeni, x.p, 0, 0, q] : [yeni, x.p, (1 - e) * uzak, (1 - e) * uzak * 0.32, sinirla(q * 6)]); }
          }
          c.globalAlpha = 1; c.drawImage(taban, 0, 0); cevre(yeni, sinirla((z - cevreBas) / cevreSure));
          for (const [r, p, d, h, a] of havada) d ? ucur(r, p, d, h, a) : yapistir(c, r, p, a);
          if (tur !== 'zaman') c.drawImage(on, 0, 0); // öndeki ağaçlar parçaların önünde kalır
          if (z < Math.max(bitis, cevreBas + cevreSure)) return requestAnimationFrame(kare);
          c.globalAlpha = 1; c.drawImage(yeni, 0, 0); bitti(true);
        };
        requestAnimationFrame(kare);
      });
    },
  };
}
