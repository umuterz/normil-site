// C-60 sistemi görselleri: 1 = profil köşe kesiti, 2 = çift kanatlı kapı ve vitrin, 3 = tek kanatlı ofis girişi.
// Kullanım: ./c60 sahne genislik yukseklik ornek cikti.ppm [x0 y0 x1 y1]   (ölçüler mm; son dört sayı yalnız o bölgeyi çizer)
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <vector>
#include <atomic>
#include <algorithm>
using namespace std;
struct V{double x,y,z;};
static V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
static V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static V operator*(V a,double s){return{a.x*s,a.y*s,a.z*s};}
static V operator*(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
static double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static V nrm(V a){return a*(1/sqrt(dot(a,a)));}
struct R{unsigned long long s;double operator()(){s^=s<<13;s^=s>>7;s^=s<<17;return(s>>11)*(1.0/9007199254740992.0);}};
enum M{BOYA,HAM,CONTA,CITA,CAMK,FON,DUVAR,ZEMIN,ODA,TAVAN,AHSAP,CELIK};
struct H{double d;int m;};
static int S;static bool OF=false; // OF: sahne 3, sahne 2'nin ofis düzeni
static double kut2(double u,double z,double u0,double u1,double z0,double z1){
  double a=max(u0-u,u-u1),b=max(z0-z,z-z1);return min(max(a,b),0.0)+sqrt(max(a,0.)*max(a,0.)+max(b,0.)*max(b,0.));}
static double kut3(V p,V a,V b){double x=max(a.x-p.x,p.x-b.x),y=max(a.y-p.y,p.y-b.y),z=max(a.z-p.z,p.z-b.z);
  double X=max(x,0.),Y=max(y,0.),Z=max(z,0.);return min(max(x,max(y,z)),0.)+sqrt(X*X+Y*Y+Z*Z);}
static double dogru(double u,double z,double a,double b,double c,double d,double r){
  double x=c-a,y=d-b,t=((u-a)*x+(z-b)*y)/(x*x+y*y);t=min(1.,max(0.,t));return hypot(u-a-t*x,z-b-t*y)-r;}
static void ek(H&h,double d,int m){if(d<h.d){h.d=d;h.m=m;}}
static double boru(double u,double z,double u0,double u1,double z0,double z1,double e){
  return max(kut2(u,z,u0,u1,z0,z1),-kut2(u,z,u0+e,u1-e,z0+e,z1-e));}
// --- profil kesiti: u dış kenardan içeri, z derinlik 0..60
static H kesit(double u,double z){H h{1e9,BOYA};const double e=1.8;
  // kasa
  ek(h,boru(u,z,5,45,0,60,e),BOYA);
  ek(h,kut2(u,z,0,5,0,1.8),BOYA);ek(h,kut2(u,z,0,5,58.2,60),BOYA);
  for(double c:{19.,41.}){ek(h,kut2(u,z,0,5,c-.8,c+.8),BOYA);ek(h,kut2(u,z,0,1.6,c-3,c+3),BOYA);}
  ek(h,kut2(u,z,45,58,58.2,60),BOYA);ek(h,kut2(u,z,56.4,58,53,60),BOYA); // arka bini
  ek(h,kut2(u,z,45,49,8,9.4),BOYA);ek(h,kut2(u,z,47.6,49,8,13),BOYA);
  // kanat
  ek(h,boru(u,z,62,104,0,60,e),BOYA);
  ek(h,kut2(u,z,50,62,0,1.8),BOYA);ek(h,kut2(u,z,50,51.6,0,6.5),BOYA);
  ek(h,kut2(u,z,56,62,50,51.4),BOYA);
  // fitiller
  ek(h,kut2(u,z,45.2,51,2.4,7)-.4,CONTA);ek(h,kut2(u,z,57.6,61.6,53.5,57.6)-.4,CONTA);
  // cam çıtaları (iki taraf)
  for(int k=0;k<2;k++){double w=k?60-z:z;
    ek(h,kut2(u,w,104.6,126,0,1.5),BOYA);ek(h,kut2(u,w,124.5,126,0,15),BOYA);
    ek(h,dogru(u,w,125.2,14.3,107,19,.75),BOYA);ek(h,kut2(u,w,104.6,106.2,16.5,22),BOYA);
    ek(h,kut2(u,w,104,109,5,6.4),BOYA);ek(h,kut2(u,w,107.6,109,1.5,6.4),BOYA);
    ek(h,kut2(u,w,119,127.4,16.2,19.4)-.5,CONTA);}
  // çift cam ara çıtası, takoz
  ek(h,kut2(u,z,114,121,24.2,35.8),CITA);ek(h,kut2(u,z,110,113.6,24.2,35.8),CONTA);
  ek(h,kut2(u,z,104.4,109.4,24,36),CONTA);
  return h;}
const double LX=330,LY=350,KC=560; // kesim düzlemleri, cam çaprazı
static H sahne1(V p){H h{1e9,FON};
  double u=min(p.x,p.y);H k=kesit(u,p.z);
  double kes=max(p.x-LX,p.y-LY);
  k.d=max(k.d,kes);ek(h,k.d,k.m);
  // cam kenarları (çapraz kesim)
  for(double z0:{20.,36.}){double c=(p.x+p.y-KC)*.70710678;
    double d=max(max(109.6-u,abs(p.z-z0-2)-2),max(abs(c)-1.3,max(p.x-LX-24,p.y-LY-24)));ek(h,d,CAMK);
    d=max(max(109.6-u,abs(p.z-z0-2)-2),max(c,max(abs(p.x-LX-23)-1.3,p.y-LY-24)));ek(h,d,CAMK);
    d=max(max(109.6-u,abs(p.z-z0-2)-2),max(c,max(abs(p.y-LY-23)-1.3,p.x-LX-24)));ek(h,d,CAMK);}
  // zemin + kavisli fon
  double a=p.y,b=1500-p.z,r=500;double f=(a<r&&b<r)?r-hypot(r-a,r-b):min(a,b);ek(h,f,FON);
  return h;}
// --- sahne 2: vitrin 4200x2850; cephe z=0, içerisi z>0
static double hal(V p,double x0,double x1,double y0,double y1,double g,double z0,double z1,double gAlt){
  double d=kut3(p,{x0,y0,z0},{x1,y1,z1});return max(d,-kut3(p,{x0+g,y0+gAlt,z0-50},{x1-g,y1-g,z1+50}));}
static void pano(H&h,V p,double x0,double x1,double y0,double y1){ // sabit camlı göz: kasa+çıta
  ek(h,hal(p,x0,x1,y0,y1,45,0,60,45),BOYA);ek(h,hal(p,x0+43,x1-43,y0+43,y1-43,23,3,57,23),BOYA);
  ek(h,hal(p,x0+64,x1-64,y0+64,y1-64,4,18,42,4),CONTA);}
static void kanat(H&h,V p,double x0,double x1,double y0,double y1){
  ek(h,hal(p,x0,x1,y0,y1,54,0,60,150),BOYA);ek(h,hal(p,x0+52,x1-52,y0+148,y1-52,23,3,57,23),BOYA);
  ek(h,hal(p,x0+73,x1-73,y0+169,y1-73,4,18,42,4),CONTA);}
static double W=2100,YK=2850;
const double KX0=525,KX1=1555; // ofis kapısı kanadı
static H sahne2(V p){H h{1e9,DUVAR};
  double duv=max(kut3(p,{-60000,-50,-40},{60000,9000,260}),-kut3(p,{-W-4,-100,-300},{W+4,YK+4,600}));ek(h,duv,DUVAR);
  ek(h,p.y+ (p.z<0?0.:0.),p.z<30?ZEMIN:AHSAP);
  // oda kabuğu
  ek(h,p.z>150?min(min(p.x+3600,3600-p.x),6500-p.z):1e9,ODA);
  if(p.z<=150)ek(h,max(150-p.z,60.),ODA);
  if(p.z>150)ek(h,3300-p.y,TAVAN);else ek(h,max(max(3300-p.y,150-p.z),40.),TAVAN);
  double q=kut3(p,{-W-20,-10,-80},{W+20,YK+20,90});
  if(q>120){ek(h,q,BOYA);}
  else{
    if(OF){
      for(double x:{-1600.,-560.}){pano(h,p,x,x+1040,0,2250);pano(h,p,x,x+1040,2250,YK);}pano(h,p,480,1600,2250,YK);
      ek(h,kut3(p,{480,0,0},{KX0-3,2250,60}),BOYA);ek(h,kut3(p,{KX1+3,0,0},{1600,2250,60}),BOYA);ek(h,kut3(p,{480,2205,0},{1600,2250,60}),BOYA);
      kanat(h,p,KX0,KX1,8,2200);double kx=KX0+42;
      ek(h,max(hypot(p.x-kx,p.z+58)-15,abs(p.y-1100)-300),CELIK);
      for(double y:{880.,1320.})ek(h,max(hypot(p.x-kx,p.y-y)-8,max(-58-p.z,p.z-2)),CELIK);
      ek(h,max(hypot(p.x-kx,p.y-700)-13,max(-6-p.z,p.z-2)),CELIK);
      for(double y:{260.,1120.,1960.})ek(h,max(hypot(p.x-KX1-1.5,p.z+9)-9,abs(p.y-y)-48),BOYA);
    }else{
    pano(h,p,-W,-880,0,2250);pano(h,p,880,W,0,2250);
    pano(h,p,-W,-880,2250,YK);pano(h,p,-880,880,2250,YK);pano(h,p,880,W,2250,YK);
    // kapı kasası ve kanatlar
    ek(h,kut3(p,{-880,0,0},{-835,2250,60}),BOYA);ek(h,kut3(p,{835,0,0},{880,2250,60}),BOYA);ek(h,kut3(p,{-880,2205,0},{880,2250,60}),BOYA);
    kanat(h,p,-830,-2.5,8,2200);kanat(h,p,2.5,830,8,2200);
    double ax=abs(p.x);V m{ax,p.y,p.z};
    // boru çekme kol + ayaklar, silindir
    double kol=max(hypot(ax-42,p.z+58)-15,abs(p.y-1100)-300);ek(h,kol,CELIK);
    for(double y:{880.,1320.})ek(h,max(hypot(ax-42,p.y-y)-8,max(-58-p.z,p.z-2)),CELIK);
    if(p.x>0)ek(h,max(hypot(ax-42,p.y-700)-13,max(-6-p.z,p.z-2)),CELIK);
    // menteşeler
    for(double y:{260.,1120.,1960.})ek(h,max(hypot(ax-832.5,p.z+9)-9,abs(p.y-y)-48),BOYA);}
  }
  if(OF){ // toplantı masası, ahşap duvar paneli, dolap
    ek(h,kut3(p,{-1500,715,2500},{900,750,3600})-3,AHSAP);
    for(double x:{-1300.,700.})ek(h,kut3(p,{x-25,0,2750},{x+25,715,3350}),BOYA);
    ek(h,kut3(p,{-3600,0,6440},{-900,3300,6500}),AHSAP);
    ek(h,kut3(p,{300,0,6000},{2900,820,6500})-3,ODA);ek(h,kut3(p,{270,820,5970},{2930,850,6500}),AHSAP);
    return h;}
  // içeride sade tezgâh ve raf
  ek(h,kut3(p,{-2300,0,4300},{-300,1000,4950})-4,ODA);ek(h,kut3(p,{-2340,1000,4260},{-260,1045,4990}),AHSAP);
  for(double y:{900.,1500.,2100.})ek(h,kut3(p,{700,y,6050},{3000,y+40,6500}),AHSAP);
  return h;}
static H harita(V p){return S==1?sahne1(p):sahne2(p);}
static V normal(V p){double e=S==1?.03:.15;H a=harita(p+V{e,-e,-e}),b=harita(p+V{-e,-e,e}),c=harita(p+V{-e,e,-e}),d=harita(p+V{e,e,e});
  return nrm(V{1,-1,-1}*a.d+V{-1,-1,1}*b.d+V{-1,1,-1}*c.d+V{1,1,1}*d.d);}
static double yum(double a,double b,double x){x=min(1.,max(0.,(x-a)/(b-a)));return x*x*(3-2*x);}
static V gok(V d){
  if(S==1){double g=.50+.25*d.y;V c{g,g*1.005,g*1.02};
    double a=dot(d,nrm({-.75,.75,-.55}));c=c+V{1,.985,.96}*(5.2*yum(.86,.93,a));
    double b=dot(d,nrm({.95,.35,-.25}));c=c+V{.95,.98,1}*(2.6*yum(.9,.96,b));
    double e=dot(d,nrm({.15,.95,.3}));c=c+V{1,1,1}*(2.2*yum(.8,.92,e));return c;}
  double t=max(d.y,0.);V c=V{.80,.88,1.0}*(1.05-.45*t);
  c=c+V{1,.9,.75}*(3.0*yum(.8,.97,dot(d,nrm({-.6,.7,-.6}))));
  if(d.z<0){double az=atan2(d.x,-d.z),k=floor(az*7);double r=sin(k*12.9898)*43758.5453;r-=floor(r);
    double hh=.16+.2*r;double w=yum(hh+.004,hh-.004,d.y);V b=V{.30,.31,.33}*(.8+.5*r);
    double px=az*70-floor(az*70),py=d.y*40-floor(d.y*40);if(px>.3&&px<.75&&py>.3&&py<.8)b=b*.6;
    c=c*(1-w)+b*w;}
  return c;}
static double tar(double x,double z){double s=sin(floor(x)*127.1+floor(z)*311.7)*43758.5453;return s-floor(s);}
static double pur(double x,double z){double a=x-floor(x),b=z-floor(z);a=a*a*(3-2*a);b=b*b*(3-2*b);
  return (tar(x,z)*(1-a)+tar(x+1,z)*a)*(1-b)+(tar(x,z+1)*(1-a)+tar(x+1,z+1)*a)*b;}
struct Y{V renk;double f0,puruz;bool metal;V isik;};
static Y yuzey(int m,V p,V n){Y y{{.8,.8,.8},.04,.5,false,{0,0,0}};
  V boya{.047,.056,.064};
  switch(m){
   case BOYA:y.renk=boya;y.puruz=.32;
     if(S==1){bool kes=p.x>LX-.06||p.y>LY-.06;double u=min(p.x,p.y);
       bool ic=(u>6.6&&u<43.4&&p.z>1.6&&p.z<58.4)||(u>63.6&&u<102.4&&p.z>1.6&&p.z<58.4)||(u>104.2&&u<124.6&&p.z>1.4&&p.z<58.6)||(u<4.8&&p.z>1.6&&p.z<58.4);
       if(kes){y.renk={.90,.905,.91};y.puruz=.3;y.metal=true;}
       else if(ic){y.renk={.50,.51,.525};y.puruz=.6;}
       else if(abs(p.x-p.y)<.22&&abs(n.z)>.8)y.renk={.008,.008,.009};}
     break;
   case CONTA:y.renk={.016,.016,.017};y.puruz=.6;break;
   case CITA:y.renk={.55,.56,.57};y.puruz=.35;y.metal=true;break;
   case CAMK:y.renk={.035,.15,.12};y.puruz=.15;break;
   case FON:y.renk={.80,.81,.83};y.f0=0;break;
   case DUVAR:{double g=.52+.05*pur(p.x/260,p.y/260)+.03*pur(p.x/35,p.y/35);double fx=fmod(p.x+90600,1510),fy=fmod(p.y+7000-YK,1000);
     if(p.z<0&&(fx<9||fy<9))g*=.35;y.renk={g,g*.985,g*.955};y.f0=.02;y.puruz=.8;break;}
   case ZEMIN:{double g=.36+.05*pur(p.x/90,p.z/90)+.05*tar((p.x+300)/600,p.z/600);double fx=fmod(p.x+60300,600),fz=fmod(p.z+60000,600);if(fx<7||fz<7)g*=.45;y.renk={g,g*.99,g*.97};y.puruz=.6;break;}
   case AHSAP:{double k=floor(p.x/180);double g=.8+.25*tar(k,floor((p.z+k*730)/1900))+.12*pur(p.x/9,p.z/260);y.renk=V{.46,.31,.19}*g;y.puruz=.35;break;}
   case ODA:y.renk={.78,.765,.735};y.f0=.02;y.puruz=.7;break;
   case TAVAN:{y.renk={.8,.79,.77};double fx=fmod(p.x+12000+900,1800);if(p.z>500&&fx>780&&fx<1020)y.isik=V{1,.92,.80}*4.5;else y.isik=V{1,.93,.84}*.75;break;}
   case CELIK:y.renk={.72,.72,.71};y.puruz=.2;y.metal=true;break;}
  return y;}
// ince cam levhaları: en yakın kesişim
static double cam(V o,V d,double tm,double&co){double en=1e18;
  auto dene=[&](double z){if(abs(d.z)<1e-9)return;double t=(z-o.z)/d.z;if(t<(S==1?.02:.5)||t>tm||t>en)return;V p=o+d*t;bool ok;
    if(S==1){double u=min(p.x,p.y);ok=u>110&&p.x<LX+22&&p.y<LY+22&&p.x+p.y<KC-1;}
    else{double x=abs(p.x);ok=p.y>0&&p.y<YK&&x<W; if(ok&&OF){if(p.y<2205&&p.x>KX0-3&&p.x<KX1+3)ok=p.y>150&&p.x>KX0+52&&p.x<KX1-52;}else if(ok&&p.y<2205&&x<835)ok=p.y>150&&x>55&&x<778;}
    if(ok){en=t;co=abs(d.z);}};
  if(S==1){dene(22);dene(38);}else{dene(27);dene(33);}
  return en;}
struct OZ{V a,n;double t;};
static V izle(V o,V d,R&r,OZ&oz,bool ilk=true){V L{0,0,0},T{1,1,1};double uz=S==1?6000:40000,eps=S==1?.006:.04;
  for(int b=0;b<9;b++){
    if(S==2&&!ilk&&o.z<-1&&d.z<0){L=L+T*(d.y>=0?gok(d):V{1,1,1}*(.14+.42*yum(0,1,-d.z)));break;}
    double t=0;H h{0,0};bool vur=false;
    for(int i=0;i<420;i++){V p=o+d*t;h=harita(p);if(h.d<eps*(1+t*.0004)){vur=true;break;}t+=h.d;if(t>uz)break;
      if(S==1?(p.z<-1500||p.y>2500||abs(p.x)>4000):(p.z<-120&&d.z<=0&&d.y>=0)||p.y>9000)break;}
    double co=1,tc=cam(o,d,vur?t:uz,co);
    if(tc<1e17){double f=.04+.96*pow(1-co,5);f=2*f/(1+f);V p=o+d*tc;
      if(ilk){V e=d;e.z=-e.z;OZ bos;L=L+T*izle(p+V{0,0,e.z>0?.05:-.05},e,r,bos,false)*f;T=T*V{.955,.98,.97}*(1-f);o=p+d*(S==1?.03:.6);b--;continue;}
      if(r()<f){d.z=-d.z;o=p+V{0,0,d.z>0?.05:-.05};}
      else{o=p+d*(S==1?.03:.6);T=T*V{.955,.98,.97};b--; if(r()<.0005)break;}
      continue;}
    if(!vur){{V k=T*gok(d);double q=max(k.x,max(k.y,k.z));if(!ilk&&q>4)k=k*(4/q);L=L+k;}break;}
    V p=o+d*t,n=normal(p);if(dot(n,d)>0)n=n*-1;Y y=yuzey(h.m,p,n);L=L+T*y.isik;bool bas=ilk;if(ilk){ilk=false;oz={y.renk+y.isik*.1,n,t};}
    double c=max(0.,-dot(n,d));double f=y.f0+(1-y.f0)*pow(1-c,5)*(1-y.puruz*.8);
    auto kure=[&]{double z=2*r()-1,a=6.283185307*r(),q=sqrt(max(0.,1-z*z));return V{q*cos(a),q*sin(a),z};};
    double ps=y.metal?1:(bas?max(f,.4):f);if(y.metal||r()<ps){if(!y.metal)T=T*(f/ps);V k=d-n*(2*dot(d,n));V q=nrm(k+kure()*(y.puruz*y.puruz*cbrt(r())*1.6));if(dot(q,n)<=0)q=nrm(q-n*(2*dot(q,n)));d=q;if(y.metal)T=T*y.renk;}
    else{d=nrm(n+kure()*.9999);T=T*y.renk*((1-f)/(1-ps));}
    o=p+n*(eps*4*(1+t*.0006));
    if(b>2){double q=max(T.x,max(T.y,T.z));if(r()>q)break;T=T*(1/q);}
  }
  double m=max(L.x,max(L.y,L.z));if(m>9)L=L*(9/m);return L;}
int main(int c,char**v){S=atoi(v[1]);if(S==3){S=2;OF=true;W=1600;YK=2800;}int bx=0,by=0,ex=1<<30,ey=1<<30;if(c>9){bx=atoi(v[6]);by=atoi(v[7]);ex=atoi(v[8]);ey=atoi(v[9]);}int w=atoi(v[2]),h=atoi(v[3]),n=atoi(v[4]);vector<V>f(w*h);vector<OZ>B(w*h);
  V g,bak;double odak;if(S==1){g={1010,640,-900};bak={190,186,30};odak=3.05;}else{g={-1900,1500,-5200};bak={-70,1440,0};odak=1.78;if(OF){g={2350,1480,-4300};bak={120,1400,0};odak=1.5;}}
  V i=nrm(bak-g),sg=nrm(cross({0,1,0},i)),yk=cross(i,sg);
  if(S==2){i=nrm({i.x,0,i.z});sg=nrm(cross({0,1,0},i));yk={0,1,0};}
  atomic<int>s{0};vector<thread>T;int is=max(1,(int)thread::hardware_concurrency()-2);
  for(int k=0;k<is;k++)T.emplace_back([&]{int y;while((y=s++)<h)for(int x=0;x<w;x++){if(x<bx||y<by||x>=ex||y>=ey)continue;R r{(unsigned long long)(y*w+x+1)*0x9E3779B97F4A7C15ULL|1};for(int q=0;q<8;q++)r();
    V t{0,0,0};OZ o{{0,0,0},{0,0,0},0};for(int a=0;a<n;a++){OZ z{{1,1,1},{0,0,0},9000};double X=(x+r()-w*.5)/(w*.5),Y=(h*.5-y-r())/(w*.5);if(S==2)Y-=.0;t=t+izle(g,nrm(i*odak+sg*X+yk*Y),r,z);o.a=o.a+z.a;o.n=o.n+z.n;o.t+=z.t;}f[y*w+x]=t*(1./n);double k=1./n;B[y*w+x]={o.a*k,o.n*k,o.t*k};}});
  for(auto&t:T)t.join();
  // yüzey bilgisiyle yönlendirilen gürültü temizliği
  for(int gec=0;gec<2;gec++){vector<V>G=f,O(w*h);s=0;for(int Y=0;Y<h;Y++)for(int X=0;X<w;X++){V q{0,0,0};int c=0;for(int b=-1;b<2;b++)for(int a=-1;a<2;a++){int i=X+a,j=Y+b;if(i<0||j<0||i>=w||j>=h)continue;q=q+f[j*w+i];c++;}O[Y*w+X]=q*(1./c);}T.clear();int ad=gec?2:1;double ren=gec?.10:.22;
   for(int k=0;k<is;k++)T.emplace_back([&]{int y;while((y=s++)<h)for(int x=0;x<w;x++){if(x<bx||y<by||x>=ex||y>=ey)continue;int m=y*w+x;V u{0,0,0};double A=0;
    auto ort=[&](int X,int Y){return O[Y*w+X];};
    V om=ort(x,y);double lo=(om.x+om.y+om.z)/3+.03;
    for(int b=-5;b<=5;b++)for(int a=-5;a<=5;a++){int X=x+a*ad,Y=y+b*ad;if(X<0||Y<0||X>=w||Y>=h)continue;int q=Y*w+X;
      V da=B[q].a-B[m].a,dn=B[q].n-B[m].n,dc=ort(X,Y)-om;double dt=(B[q].t-B[m].t)/(B[m].t*.02);
      double e=dot(da,da)/(.0009)+dot(dn,dn)/.02+dt*dt+dot(dc,dc)/(3*lo*lo*ren*ren)+(a*a+b*b)/18.;double g=exp(-e);u=u+f[q]*g;A+=g;}
    G[m]=u*(1/A);}});
   for(auto&t:T)t.join();f=G;}
  double p=S==1?.92:1.05;auto ton=[&](double a){a*=p;a=(a*(2.51*a*.6+.03*1))/(a*(2.43*a*.6+.59)+.14);return pow(min(1.,max(0.,a)),1/2.2);};
  FILE*o=fopen(v[5],"wb");fprintf(o,"P6 %d %d 255\n",w,h);for(V q:f){unsigned char b[3]={(unsigned char)(ton(q.x)*255+.5),(unsigned char)(ton(q.y)*255+.5),(unsigned char)(ton(q.z)*255+.5)};fwrite(b,1,3,o);}fclose(o);}
