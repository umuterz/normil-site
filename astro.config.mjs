import { defineConfig } from 'astro/config';
// GitHub Actions adresi kendisi verir; alan adı bağlanınca SITE_URL ve BASE_PATH otomatik değişir.
export default defineConfig({
  site: process.env.SITE_URL || 'http://localhost:4321',
  base: process.env.BASE_PATH || '/',
  trailingSlash: 'ignore',
  build: { inlineStylesheets: 'never' },
});
