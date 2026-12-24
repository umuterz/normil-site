import { acik, u } from '../lib/veri.js';
export const GET = ({ site }) => new Response(acik ? `User-agent: *\nAllow: /\nDisallow: ${u('panel/')}\nSitemap: ${new URL(u('sitemap.xml'), site)}\n` : 'User-agent: *\nDisallow: /\n');
