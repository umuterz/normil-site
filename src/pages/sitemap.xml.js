import { getStaticPaths } from './[...yol].astro';
import { u } from '../lib/veri.js';
export const GET = async ({ site }) => {
  const m = (y) => new URL(u(y), site).href;
  const s = (await getStaticPaths()).map(({ props: { dil, yollar } }) => `<url><loc>${m(yollar[dil])}</loc><xhtml:link rel="alternate" hreflang="tr" href="${m(yollar.tr)}"/><xhtml:link rel="alternate" hreflang="en" href="${m(yollar.en)}"/></url>`);
  return new Response(`<?xml version="1.0" encoding="UTF-8"?><urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9" xmlns:xhtml="http://www.w3.org/1999/xhtml">${s.join('')}</urlset>`, { headers: { 'Content-Type': 'application/xml' } });
};
