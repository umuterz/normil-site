// Arayüz metinleri. Sayfa içerikleri src/icerik altındadır.
export const DILLER = ['tr', 'en'];
export const YOL = {
  tr: { home: '', systems: 'sistemler', projects: 'projeler', quote: 'teklif-al', about: 'hakkimizda', contact: 'iletisim', privacy: 'kvkk', quality: 'belgeler' },
  en: { home: 'en', systems: 'en/systems', projects: 'en/projects', quote: 'en/get-a-quote', about: 'en/about', contact: 'en/contact', privacy: 'en/privacy', quality: 'en/documents' },
};
export const GRUPLAR = {
  cladding: { tr: 'Cephe Kaplama ve Levha Sistemleri', en: 'Facade cladding and panel systems' },
  facade: { tr: 'Cephe Sistemleri', en: 'Facade systems' },
  sliding: { tr: 'Sürme ve Katlanır Sistemler', en: 'Sliding and folding systems' },
  windows: { tr: 'Kapı ve Pencere Sistemleri', en: 'Door and window systems' },
  interior: { tr: 'İç Mekân Sistemleri', en: 'Interior systems' },
  services: { tr: 'Tasarım ve Proje Hizmetleri', en: 'Design and project services' },
};
export const TURLER = {
  office: { tr: 'Ofis ve plaza', en: 'Office' }, residential: { tr: 'Konut', en: 'Residential' }, hotel: { tr: 'Otel', en: 'Hotel' },
  retail: { tr: 'Mağaza ve AVM', en: 'Retail' }, industrial: { tr: 'Sanayi', en: 'Industrial' }, healthcare: { tr: 'Sağlık', en: 'Healthcare' },
  education: { tr: 'Eğitim', en: 'Education' }, public: { tr: 'Kamu', en: 'Public' }, other: { tr: 'Diğer', en: 'Other' },
};
export const M = {
  tr: {
    atla: 'İçeriğe geç', menu: 'Menü', kapat: 'Kapat', anaSayfa: 'Ana sayfa', sistemler: 'Sistemler', projeler: 'Projeler', hakkimizda: 'Hakkımızda', iletisim: 'İletişim',
    belgeler: 'Belgeler', kvkk: 'KVKK', kariyer: 'Kariyer', kurumsal: 'Kurumsal', teklif: 'Teklif al', ara: 'Ara', digerDil: 'English', test: 'Deneme sürümü. Site henüz yayında değil.',
    acilis: 'Alüminyum cephe, kaplama ve doğrama sistemlerinde keşiften projelendirmeye, imalattan montaja tek ekip.', dene: { baslik: 'Cepheyi deneyin', metin: 'Aynı binayı farklı sistem ve renklerle görün.', kisa: ['Silikon cephe', 'Kapaklı cephe', 'Kompozit panel', 'Mesh kaplama'], sistem: 'Cephe sistemi', renk: 'Alüminyum rengi', renkler: ['Antrasit', 'Gümüş gri', 'Bronz', 'Beyaz'], zaman: 'Günün saati', zamanlar: ['Gündüz', 'Gece'], incele: 'Sistemi inceleyin', not: ['Temsilî görsel.', 'Renk ve detaylar projeye göre belirlenir.'], cizim: 'Temsilî bina görseli' }, projeGor: 'Projeleri inceleyin', adet: (n) => `${n} seçenek`, sehir: 'şehirde uygulama', cizim: 'Çizim: betonarme iskelete önce alüminyum profillerin, sonra camların takılmasıyla tamamlanan bina cephesi', incele: 'İnceleyin',
    tumProjeler: 'Tüm projeler', sistem: 'sistem', oneCikan: 'Öne çıkan proje', gorsellestirme: 'Mimari görselleştirme', tumu: 'Tümü', proje: 'proje',
    lokasyon: 'Lokasyon', yil: 'Yıl', tur: 'Proje türü', isveren: 'İşveren', alan: 'Cephe alanı', kullanilan: 'Kullanılan sistemler', kapsam: 'İşin kapsamı', kunye: 'Proje bilgileri', sonraki: 'Sonraki proje',
    teknik: 'Teknik bilgiler', katalog: 'Kataloğu indirin (PDF)', buSistemle: 'Bu sistemi kullandığımız projeler', projelerimizden: 'Projelerimizden', sistemTeklif: 'Bu sistem için teklif al',
    telefon: 'Telefon', whatsapp: 'WhatsApp', eposta: 'E-posta', adres: 'Adres', saat: 'Çalışma saatleri', markalar: 'Çalıştığımız markalar', markaMetin: 'Projelerimizde kullandığımız profil, cam, panel ve aksesuar markaları.', durdur: 'Kaymayı durdur', konum: 'Konum ve iletişim', haritaAd: 'Normil Yapı Sistemleri konumu, Google Haritalar', yorumlar: 'Müşterilerimiz ne diyor?', fabrika: 'Üretimden',
    belgeTitle: 'Belgelerimiz', belgeLede: 'Kalite, üretim ve uygunluk belgelerimiz.', belgeAc: 'Belgeyi açın', gelecek: 'Bilgi gelecek', onceki: 'Önceki', sonrakiF: 'Sonraki', buyut: 'Fotoğrafı büyütün', eskiSite: 'Aradığınız sayfa bulunamadı',
    form: { proje: 'Proje', yer: 'Proje yeri', yerO: 'İl, ilçe', bina: 'Bina türü', secin: 'Seçin', asama: 'Proje aşaması', asamalar: ['Proje aşamasında', 'İnşaat sürüyor', 'Mevcut bina, yenileme'], sistem: 'İlgilendiğiniz sistemler', coklu: 'birden fazla seçilebilir', emin: 'Emin değilim, önerin', alan: 'Yaklaşık cephe alanı (m²)', alanI: 'Bilmiyorsanız boş bırakın; çizimden hesaplarız.', istege: 'isteğe bağlı', not: 'Notlar', notO: 'Takvim, renk tercihi, özel istekler', kisi: 'İletişim', ad: 'Ad soyad', firma: 'Firma', cizim: 'Düğmeye basınca bilgileriniz hazır bir e-posta olarak açılır. Çizimleri, cephe görünüşünü ya da binanın fotoğrafını ekleyip gönderebilirsiniz.', onay1: 'Aydınlatma metnini', onay2: ' okudum; teklif için benimle iletişime geçilmesini kabul ediyorum.', posta: 'E-posta ile gönder', acilmadi: 'E-posta uygulamanız açılmadı mı?', acilmadiM: 'Aynı mesajı Gmail’de açabilir ya da kopyalayıp şu adrese gönderebilirsiniz:', gmail: 'Gmail’de aç', kopya: 'Mesajı kopyala', kopyalandi: 'Kopyalandı', konu: 'Teklif talebi', giris: 'Merhaba, web sitesinden teklif istiyorum.' },
  },
  en: {
    atla: 'Skip to content', menu: 'Menu', kapat: 'Close', anaSayfa: 'Home', sistemler: 'Systems', projeler: 'Projects', hakkimizda: 'About', iletisim: 'Contact',
    belgeler: 'Documents', kvkk: 'Privacy', kariyer: 'Careers', kurumsal: 'Company', teklif: 'Get a quote', ara: 'Call', digerDil: 'Türkçe', test: 'Test version. The site is not live yet.',
    acilis: 'One team for aluminium facade, cladding, window and door systems, from survey and design to fabrication and installation.', dene: { baslik: 'Try a facade', metin: 'See the same building in different systems and colours.', kisa: ['Structural silicone', 'Capped curtain wall', 'Composite panel', 'Mesh cladding'], sistem: 'Facade system', renk: 'Aluminium colour', renkler: ['Anthracite', 'Silver grey', 'Bronze', 'White'], zaman: 'Time of day', zamanlar: ['Day', 'Night'], incele: 'View this system', not: ['Illustrative image.', 'Colours and details are set for each project.'], cizim: 'Illustrative building image' }, projeGor: 'View projects', adet: (n) => `${n} ${n === 1 ? 'option' : 'options'}`, sehir: 'cities with completed work', cizim: 'Drawing: a building facade completed by fixing aluminium profiles, then glass, to a concrete frame', incele: 'View',
    tumProjeler: 'All projects', sistem: 'systems', oneCikan: 'Featured project', gorsellestirme: 'Architectural visualisation', tumu: 'All', proje: 'projects',
    lokasyon: 'Location', yil: 'Year', tur: 'Project type', isveren: 'Client', alan: 'Facade area', kullanilan: 'Systems used', kapsam: 'Scope of work', kunye: 'Project details', sonraki: 'Next project',
    teknik: 'Technical data', katalog: 'Download the catalogue (PDF)', buSistemle: 'Projects where we used this system', projelerimizden: 'From our projects', sistemTeklif: 'Get a quote for this system',
    telefon: 'Phone', whatsapp: 'WhatsApp', eposta: 'Email', adres: 'Address', saat: 'Working hours', markalar: 'Brands we work with', markaMetin: 'The profile, glass, panel and hardware brands we use in our projects.', durdur: 'Pause the slider', konum: 'Location and contact', haritaAd: 'Normil Yapı Sistemleri location, Google Maps', yorumlar: 'What our clients say', fabrika: 'From our production',
    belgeTitle: 'Our documents', belgeLede: 'Our quality, production and conformity documents.', belgeAc: 'Open the document', gelecek: 'To be confirmed', onceki: 'Previous', sonrakiF: 'Next', buyut: 'Enlarge photo', eskiSite: 'Page not found',
    form: { proje: 'Project', yer: 'Project location', yerO: 'City, district', bina: 'Building type', secin: 'Choose', asama: 'Project stage', asamalar: ['At design stage', 'Under construction', 'Existing building, renovation'], sistem: 'Systems you are interested in', coklu: 'choose as many as you like', emin: 'Not sure, please advise', alan: 'Approximate facade area (m²)', alanI: 'Leave it empty if you do not know; we will measure it from the drawings.', istege: 'optional', not: 'Notes', notO: 'Schedule, colour preference, special requests', kisi: 'Contact', ad: 'Full name', firma: 'Company', cizim: 'The button opens a ready-made email with your details. Attach the drawings, the facade elevation or a photo of the building, then send it.', onay1: 'I have read the privacy notice', onay2: ' and agree to be contacted about this quote.', posta: 'Send by email', acilmadi: 'Did your email app not open?', acilmadiM: 'Open the same message in Gmail, or copy it and send it to:', gmail: 'Open in Gmail', kopya: 'Copy the message', kopyalandi: 'Copied', konu: 'Quote request', giris: 'Hello, I would like a quote through the website.' },
  },
};
