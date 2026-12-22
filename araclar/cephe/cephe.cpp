// Cephe görselleştirici: ışın izleyerek (path tracing) bina görseli üretir.
// kullanım: cephe <silikon|kapakli|kompozit|mesh|iskelet> <gunduz|gece> <en> <boy> <ornek> <cikis> <is parcacigi>
// Çıkış: her piksel için profil rengine bağlı katmanlar (L0 + renk*L1 + renk^2*L2) ve gürültü temizliği için albedo+normal; float32.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <algorithm>
using namespace std;
typedef float F;
struct V{F x,y,z;V(F a=0):x(a),y(a),z(a){}V(F a,F b,F c):x(a),y(b),z(c){}F&operator[](int i){return(&x)[i];}F operator[](int i)const{return(&x)[i];}};
V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};}V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}V operator*(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};}V operator*(V a,F b){return{a.x*b,a.y*b,a.z*b};}
F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}V nrm(V a){return a*(1/sqrtf(dot(a,a)+1e-20f));}V mix(V a,V b,F t){return a*(1-t)+b*t;}F lum(V a){return .3f*a.x+.6f*a.y+.1f*a.z;}
F clampf(F a,F l,F h){return a<l?l:a>h?h:a;}F smooth(F a,F b,F x){x=clampf((x-a)/(b-a),0,1);return x*x*(3-2*x);}
struct R{uint64_t s;R(uint64_t a):s(a*0x9E3779B97F4A7C15ull+0x1234567){for(int i=0;i<3;i++)u();}F u(){s^=s>>12;s^=s<<25;s^=s>>27;return (F)((s*2685821657736338717ull)>>40)*(1.f/16777216.f);}};
F h1(int a,int b=0,int c=0){uint32_t h=a*374761393u+b*668265263u+c*2147483647u*3u;h=(h^(h>>13))*1274126177u;h^=h>>16;h*=2246822519u;h^=h>>13;return(h&0xffffff)/16777216.f;}
F vn(F x,F y){int i=floorf(x),j=floorf(y);F a=x-i,b=y-j;a=a*a*(3-2*a);b=b*b*(3-2*b);return (h1(i,j)*(1-a)+h1(i+1,j)*a)*(1-b)+(h1(i,j+1)*(1-a)+h1(i+1,j+1)*a)*b;}
F fbm(F x,F y){F s=0,a=.5f;for(int i=0;i<5;i++){s+=a*vn(x,y);x=x*2.03f+17;y=y*2.03f+9;a*=.5f;}return s;}
enum{BETON,PROFIL,CAM,LEVHA,ORGU,ZEMIN,TAVAN,STOR,SPANDREL,SEHIR,YAPRAK,GOVDE,DUVAR,ESYA,DERZ,LAMBA};
struct P{V a,b,c;uint8_t mat,tri;int seed;};
vector<P> prims;bool gece;string sis;
void box(V a,V b,int m,int seed=0){P p;for(int i=0;i<3;i++){p.a[i]=min(a[i],b[i]);p.b[i]=max(a[i],b[i]);}p.mat=m;p.tri=0;p.seed=seed;prims.push_back(p);}
void tri(V a,V b,V c,int m,int seed=0){P p;p.a=a;p.b=b-a;p.c=c-a;p.mat=m;p.tri=1;p.seed=seed;prims.push_back(p);}
struct N{V lo,hi;int l,n;};vector<N> nodes;vector<int> idx;
void bounds(const P&p,V&lo,V&hi){if(!p.tri){lo=p.a;hi=p.b;}else for(int i=0;i<3;i++){F a=p.a[i],b=a+p.b[i],c=a+p.c[i];lo[i]=min(a,min(b,c));hi[i]=max(a,max(b,c));}}
void build(int ni,int s,int e){V lo(1e9),hi(-1e9),cl(1e9),ch(-1e9);for(int i=s;i<e;i++){V a,b;bounds(prims[idx[i]],a,b);for(int k=0;k<3;k++){lo[k]=min(lo[k],a[k]);hi[k]=max(hi[k],b[k]);F c=(a[k]+b[k])*.5f;cl[k]=min(cl[k],c);ch[k]=max(ch[k],c);}}
 nodes[ni].lo=lo;nodes[ni].hi=hi;nodes[ni].l=s;nodes[ni].n=e-s;if(e-s<=2)return;
 F best=1e30;int ba=-1,bs=0;const int K=16;for(int ax=0;ax<3;ax++){F w=ch[ax]-cl[ax];if(w<1e-6)continue;V bl[K],bh[K];int bc[K]={0};for(int k=0;k<K;k++){bl[k]=V(1e9);bh[k]=V(-1e9);}
  for(int i=s;i<e;i++){V a,b;bounds(prims[idx[i]],a,b);int k=min(K-1,(int)(((a[ax]+b[ax])*.5f-cl[ax])/w*K));bc[k]++;for(int j=0;j<3;j++){bl[k][j]=min(bl[k][j],a[j]);bh[k][j]=max(bh[k][j],b[j]);}}
  auto ar=[](V l,V h){V d=h-l;return d.x*d.y+d.y*d.z+d.z*d.x;};
  for(int c=1;c<K;c++){V l1(1e9),h_1(-1e9),l2(1e9),h2(-1e9);int n1=0,n2=0;for(int k=0;k<K;k++){V&l=k<c?l1:l2;V&h=k<c?h_1:h2;(k<c?n1:n2)+=bc[k];if(bc[k])for(int j=0;j<3;j++){l[j]=min(l[j],bl[k][j]);h[j]=max(h[j],bh[k][j]);}}if(!n1||!n2)continue;F co=ar(l1,h_1)*n1+ar(l2,h2)*n2;if(co<best){best=co;ba=ax;bs=c;}}}
 int m;if(ba<0){m=(s+e)/2;}else{F w=ch[ba]-cl[ba],c0=cl[ba];m=partition(idx.begin()+s,idx.begin()+e,[&](int q){V a,b;bounds(prims[q],a,b);return min(K-1,(int)(((a[ba]+b[ba])*.5f-c0)/w*K))<bs;})-idx.begin();if(m==s||m==e)m=(s+e)/2;}
 int l=nodes.size();nodes.resize(l+2);nodes[ni].l=l;nodes[ni].n=0;build(l,s,m);build(l+1,m,e);}
struct H{F t;V n;int p;};
bool delik(V q,V n){ // genişletilmiş metal: baklava göz
 F u=fabsf(n.x)>.5f?q.z:q.x,v=q.y;F a=u/.30f+v/.135f,b=u/.30f-v/.135f;a-=floorf(a);b-=floorf(b);F k=.17f;return a>k&&a<1-k&&b>k&&b<1-k;}
bool isect(V o,V d,H&h){V id(1/(fabsf(d.x)<1e-9f?1e-9f:d.x),1/(fabsf(d.y)<1e-9f?1e-9f:d.y),1/(fabsf(d.z)<1e-9f?1e-9f:d.z));int st[64],sp=0;st[sp++]=0;bool f=false;
 while(sp){const N&n=nodes[st[--sp]];F t0=0,t1=h.t;for(int k=0;k<3;k++){F a=(n.lo[k]-o[k])*id[k],b=(n.hi[k]-o[k])*id[k];if(a>b)swap(a,b);t0=max(t0,a);t1=min(t1,b);}if(t0>t1)continue;
  if(!n.n){const N&A=nodes[n.l];const N&B=nodes[n.l+1];F da=dot((A.lo+A.hi)*.5f-o,d),db=dot((B.lo+B.hi)*.5f-o,d);if(da<db){st[sp++]=n.l+1;st[sp++]=n.l;}else{st[sp++]=n.l;st[sp++]=n.l+1;}continue;}
  for(int i=n.l;i<n.l+n.n;i++){const P&p=prims[idx[i]];if(p.tri){V pv=cross(d,p.c);F det=dot(p.b,pv);if(fabsf(det)<1e-9f)continue;F iv=1/det;V tv=o-p.a;F u=dot(tv,pv)*iv;if(u<0||u>1)continue;V qv=cross(tv,p.b);F v=dot(d,qv)*iv;if(v<0||u+v>1)continue;F t=dot(p.c,qv)*iv;if(t>1e-4f&&t<h.t){h.t=t;h.n=nrm(cross(p.b,p.c));h.p=idx[i];f=true;}}
   else{F a0=-1e30,a1=1e30;int k0=0,k1=0;bool ok=true;for(int k=0;k<3;k++){F a=(p.a[k]-o[k])*id[k],b=(p.b[k]-o[k])*id[k];if(a>b)swap(a,b);if(a>a0){a0=a;k0=k;}if(b<a1){a1=b;k1=k;}if(a0>a1){ok=false;break;}}if(!ok)continue;
    F t=a0;int k=k0;bool in=false;if(t<=1e-4f){t=a1;k=k1;in=true;}if(t<=1e-4f||t>=h.t)continue;V nn(0);nn[k]=(d[k]>0?-1.f:1.f);if(p.mat==ORGU&&delik(o+d*t,nn))continue;h.t=t;h.n=nn;h.p=idx[i];f=true;}}}
 return f;}
V sunD=nrm(V(.80f,.62f,.42f));V sunC;
V sky(V d,bool bulut=true){F y=max(d.y,0.f);if(!gece){V c=mix(V(.78f,.86f,.95f),V(.16f,.34f,.72f),powf(clampf(y*1.25f,0,1),.55f));if(bulut&&d.y>.02f){F k=1/(d.y+.22f);F n=fbm(d.x*k*1.5f+3.1f,d.z*k*1.5f+7.7f);F m=smooth(.50f,.78f,n)*smooth(.02f,.2f,d.y);c=mix(c,V(1.08f,1.08f,1.1f)*(.8f+.45f*n),m*.75f);}return c*1.05f;}
 F s=clampf(.5f-.5f*(d.x*.8f+d.z*.2f),0,1);V hz=mix(V(.17f,.22f,.40f),V(.80f,.50f,.38f),s*s);V c=mix(hz,V(.045f,.085f,.235f),powf(clampf(y*1.7f,0,1),.5f));if(bulut&&d.y>.02f){F k=1/(d.y+.22f);F n=fbm(d.x*k*1.2f+3.1f,d.z*k*2.6f+7.7f);F m=smooth(.48f,.8f,n)*smooth(.02f,.2f,d.y);c=mix(c,mix(V(.10f,.12f,.24f),V(.7f,.36f,.30f),s*(1-y)),m*.55f);}return c*.55f;}
V sph(R&r){F z=1-2*r.u(),a=6.2831853f*r.u(),s=sqrtf(max(0.f,1-z*z));return{s*cosf(a),s*sinf(a),z};}
struct M{V a;F f0,rough;V e;bool prof;};
M surf(const P&p,V q,V n){M m;m.a=V(.5f);m.f0=0;m.rough=1;m.e=V(0);m.prof=false;switch(p.mat){
 case BETON:m.a=V(.46f,.45f,.43f)*(.88f+.2f*vn(q.x*1.7f+q.z,q.y*1.7f));break;
 case PROFIL:case ORGU:m.prof=true;m.a=V(1);m.f0=.05f;m.rough=.28f;break;
 case LEVHA:m.prof=true;m.a=V(.96f+.08f*h1(p.seed,5));m.f0=.05f;m.rough=.2f;break;
 case SPANDREL:m.a=V(.018f,.024f,.030f);m.f0=.12f;m.rough=.0f;break;
 case ZEMIN:{if(q.z>10.5f||q.x>10.5f){F e=max(q.z,q.x);if(e<10.75f){m.a=V(.42f);}else{m.a=V(.075f,.078f,.083f)*(.8f+.4f*vn(q.x*9,q.z*9));m.f0=.03f;m.rough=.35f;}}
   else{F u=q.x/1.2f,v=q.z/.6f;int j=floorf(v);u+=.5f*(j&1);int i=floorf(u);F fu=u-i,fv=v-j;m.a=V(.36f,.355f,.345f)*(.84f+.24f*h1(i,j))*(.94f+.12f*vn(q.x*5,q.z*5));if(fu<.007f||fv<.014f)m.a=m.a*.45f;m.f0=.045f;m.rough=gece?.10f:.22f;}break;}
 case TAVAN:{m.a=V(.72f);int fl=(int)(q.y*10+.5f),cx=floorf(q.x/4.5f),cz=floorf(q.z/4.5f);F r=h1(fl,cx,cz);F on=gece?(r<.74f?1.f:.05f):.35f;F u=q.x/1.5f,v=q.z/1.5f;u-=floorf(u);v-=floorf(v);if(n.y<0&&u>.36f&&u<.64f&&v>.12f&&v<.88f)m.e=mix(gece?V(1.1f,.66f,.34f):V(1,.74f,.46f),gece?V(1.08f,.76f,.50f):V(1,.88f,.70f),h1(fl,cx+9,cz))*((gece?5.6f:3.2f)*on*(.75f+.5f*h1(cx,fl,cz+4)));break;}
 case STOR:m.a=V(.74f,.72f,.68f);break;
 case SEHIR:{F t=h1(p.seed,1);V b=t<.35f?V(.55f,.50f,.44f):t<.7f?V(.62f,.60f,.57f):V(.40f,.34f,.30f);m.a=b*.8f;if(fabsf(n.y)<.5f){F u=(fabsf(n.x)>.5f?q.z:q.x)/1.9f,v=q.y/3.3f;int i=floorf(u),j=floorf(v);u-=i;v-=j;if(u>.27f&&u<.73f&&v>.22f&&v<.80f&&q.y>3.3f){m.a=V(.05f,.065f,.085f);m.f0=.08f;m.rough=.02f;if(gece&&h1(i+p.seed*31,j,fabsf(n.x)>.5f)<.36f)m.e=mix(V(1,.62f,.30f),V(1,.84f,.62f),h1(i,j,p.seed))*(.35f+.75f*h1(j,i,p.seed));}}break;}
 case YAPRAK:{F r=h1(p.seed,3);m.a=mix(V(.075f,.15f,.032f),V(.17f,.25f,.06f),r);break;}
 case GOVDE:m.a=V(.13f,.10f,.075f);break;
 case DUVAR:m.a=V(.60f,.57f,.53f);break;
 case ESYA:{F r=h1(p.seed,2);m.a=r<.4f?V(.42f,.28f,.17f):r<.7f?V(.12f,.13f,.16f):V(.55f);break;}
 case DERZ:m.a=V(.018f);break;
 case LAMBA:m.a=V(.6f);m.e=gece?V(1,.80f,.55f)*9.f:V(1,.9f,.75f)*1.5f;break;}
 return m;}
V golge(V o,V d){V t(1);for(int i=0;i<10;i++){H h;h.t=1e4;if(!isect(o,d,h))return t;if(prims[h.p].mat!=CAM)return V(0);t=t*V(.72f,.78f,.77f);o=o+d*(h.t+1e-3f);}return V(0);}
const F sunR=.010f;
// q noktasının bulunduğu katın tavan yüksekliği (bina dışındaysa 0)
F tavanY(V q){if(q.x>-.3f||q.z>-.3f||q.x<-20.7f||q.z<-14.7f)return 0;if(q.y<3.85f)return(q.x<-1.75f&&q.z<-1.75f)?3.9f:0;if(q.y<4.75f)return 0;int k=(q.y-4.75f)/3.7f;F y=4.8f+k*3.7f+2.92f;return k<5&&q.y<y-.03f?y:0;}

void iz(V o,V d,R&r,V L[3],V&alb,V&nor,F tab){bool ilkcam=true;V T(1);int pc=0;bool ilk=true;bool spec=true;F yol=0;F nY=0;V nO;
 auto ekle=[&](V c,F mx){c=T*c;F l=lum(c);if(l>mx)c=c*(mx/l);int k=min(pc,2);L[k]=L[k]+c;};
 for(int b=0;b<11;b++){H h;h.t=1e4;if(!isect(o,d,h)){V s=sky(d);if(spec&&!gece&&b>0){F k=dot(d,sunD);if(k>.9995f)s=s+V(9,8.2f,7);}ekle(s,b?7.f:3.f);if(ilk){alb=sky(d,false);nor=V(0);}return;}
  const P&p=prims[h.p];V q=o+d*h.t,n=h.n;if(dot(n,d)>0)n=n*-1.f;yol+=h.t;
  if(b==0&&h.t>38){F f=1-expf(-(h.t-38)/(gece?110.f:95.f));if(r.u()<f){V s=sky(nrm(V(d.x,.03f,d.z)),false)*(gece?.62f:1.f);ekle(s,3);if(ilk){alb=s;nor=n;}return;}}
  if(p.mat==CAM){V gn=n; // her cam çok hafif farklı eğimde: gerçek cephelerdeki yansıma kırılması
   F u=fabsf(n.x)>.5f?q.z:q.x;gn=nrm(n+V((h1(p.seed,1)-.5f)*.012f+.0035f*sinf(u*2.1f+p.seed),(h1(p.seed,2)-.5f)*.010f+.003f*sinf(q.y*1.7f+p.seed*2),(h1(p.seed,3)-.5f)*.012f));
   F c=clampf(-dot(d,gn),0,1);F fr=.13f+.87f*powf(1-c,5);if(ilk&&alb.x<0){alb=V(.3f);nor=n;}
   bool dis=dot(h.n,n)>0;F kr=ilkcam?tab:r.u();ilkcam=false;if(kr<fr){ilk=false;d=d-gn*(2*dot(d,gn));if(dot(d,n)<0)d=d-n*(2*dot(d,n));o=q+n*1e-3f;T=T*V(.93f,.98f,1.f);}else{o=q+d*2e-3f;T=T*(gece?V(.875f,.88f,.87f):V(.83f,.875f,.868f));if(lum(T)<.01f)return;}
   continue;}
  M m=surf(p,q,n);if(m.e.x>0){bool say=p.mat==LAMBA&&!spec;if(!spec&&nY>0&&p.mat==TAVAN&&fabsf(q.y-nY)<.02f&&abs((int)floorf(q.x/1.5f)-(int)floorf(nO.x/1.5f))<=3&&abs((int)floorf(q.z/1.5f)-(int)floorf(nO.z/1.5f))<=3)say=true;if(!say)ekle(m.e,spec?6.f:1.2f);}
  if(ilk){alb=m.a*(m.prof?.4f:1);nor=n;ilk=false;}
  V sn=n;if(p.mat==SPANDREL)sn=nrm(n+V((h1(p.seed,1)-.5f)*.012f,(h1(p.seed,2)-.5f)*.010f,(h1(p.seed,3)-.5f)*.012f));
  F c=clampf(-dot(d,sn),0,1),fr=m.f0>0?m.f0+(1-m.f0)*powf(1-c,5)*(1-m.rough):0;
  F kr=1;if(fr>0){kr=ilkcam&&b==0?tab:r.u();if(b==0)ilkcam=false;}if(kr<fr){V rd=d-sn*(2*dot(d,sn));if(m.rough>0){V s=sph(r)*powf(r.u(),.5f);rd=nrm(rd+s*m.rough);}if(dot(rd,n)<=0)return;if(m.rough>0&&!gece){F k=max(0.f,dot(rd,sunD));}d=rd;o=q+n*1e-3f;spec=true;continue;}
  if(m.prof)pc++;T=T*m.a;
  if(!gece){V sd=nrm(sunD+sph(r)*sunR);F cs=dot(sd,n);bool yap=p.mat==YAPRAK;if(yap&&cs<0)cs=-cs*.55f;if(cs>0){V o2=q+(dot(sd,n)>0?n:n*-1.f)*2e-3f;V g=golge(o2,sd);if(g.x>0)ekle(g*sunC*(cs*.3183f),5);}}
  nY=p.mat==TAVAN?0:tavanY(q+n*.01f);nO=q;
  if(nY>0){F cx=floorf(q.x/1.5f)+floorf(r.u()*7)-3,cz=floorf(q.z/1.5f)+floorf(r.u()*7)-3;V l((cx+.36f+.28f*r.u())*1.5f,nY,(cz+.12f+.76f*r.u())*1.5f);V w=l-(q+n*2e-3f);F d2=dot(w,w);w=nrm(w);F c1=dot(w,n),c2=w.y;if(c1>0&&c2>0&&l.x>-20.7f&&l.x<-.32f&&l.z>-14.7f&&l.z<-.32f){P tp;tp.mat=TAVAN;tp.seed=0;V e=surf(tp,l,V(0,-1,0)).e;if(e.x>0){H h2;h2.t=1e4;V o3=q+n*2e-3f;bool gor=false;for(int i=0;i<4;i++){h2.t=1e4;if(!isect(o3,w,h2))break;int mt=prims[h2.p].mat;if(mt==TAVAN){gor=true;break;}if(mt!=CAM)break;o3=o3+w*(h2.t+1e-3f);}if(gor)ekle(e*(c1*c2/max(d2,.05f)*.3183f*49*.4788f),4);}}}
  if(gece&&q.y<4.f&&q.x<9&&q.z<9&&q.x>-26&&q.z>-20){int i=min(23,(int)(r.u()*24));F a=.75f+1.5f*(i<14?i:i-14);V l=i<14?V(-a,3.90f,-.75f):V(-.75f,3.90f,-a);V o3=q+n*2e-3f,w=l-o3;F ds=sqrtf(dot(w,w));w=w*(1/ds);F c1=dot(w,n),c2=w.y;if(c1>0&&c2>.05f){H h2;h2.t=ds-.02f;if(!isect(o3,w,h2))ekle(V(1,.76f,.48f)*(c1*c2*c2/max(ds*ds,.1f)*.3183f*24*1.3f),2);}}
  F mx=max(T.x,max(T.y,T.z));if(b>3){F ps=clampf(mx*1.3f,.08f,.92f);if(r.u()>ps)return;T=T*(1/ps);}
  V nd=n;if(p.mat==YAPRAK&&r.u()<.4f)nd=n*-1.f;d=nrm(nd+sph(r)*.999f);o=q+nd*2e-3f;spec=false;}}
void agac(F x,F z,F boy,int s){R r(s*977+5);F gr=boy*.016f;auto dal=[&](V a,V b,F ra,F rb){V w=nrm(b-a),u=nrm(cross(w,V(.3f,.1f,.9f))),v=cross(w,u);for(int i=0;i<7;i++){F t=i*6.28318f/7,t2=(i+1)*6.28318f/7;V p=u*cosf(t)+v*sinf(t),q=u*cosf(t2)+v*sinf(t2);tri(a+p*ra,b+p*rb,a+q*ra,GOVDE);tri(b+p*rb,b+q*rb,a+q*ra,GOVDE);}};
 V kok(x,0,z),cat(x+(r.u()-.5f)*.3f,boy*.36f,z+(r.u()-.5f)*.3f);dal(kok,cat,gr*1.3f,gr);
 for(int k=0;k<46;k++){V s_=sph(r)*powf(r.u(),.36f);V c(x+s_.x*boy*.27f,boy*.64f+s_.y*boy*.31f,z+s_.z*boy*.27f);if(k<16)dal(cat,c,gr*.45f,gr*.08f);F rr=boy*(.055f+.05f*r.u());int n=300;for(int i=0;i<n;i++){V o=c+sph(r)*(rr*powf(r.u(),.42f));V a=sph(r),b=nrm(cross(a,sph(r)));F l=boy*.0105f*(.7f+.6f*r.u());tri(o-a*l,o+a*l,o+b*(l*.95f),YAPRAK,s*100000+k*300+i);}}}
struct Yuz{int e;F L;};
int sayac=1;
void yb(int y,F s0,F y0,F d0,F s1,F y1,F d1,int m){int sd=sayac++;if(y==0)box(V(-s0,y0,d0),V(-s1,y1,d1),m,sd);else box(V(d0,y0,-s0),V(d1,y1,-s1),m,sd);}
void bina(){const F MO=1.5f,G=4.8f,KH=3.7f;const int KAT=5;const F LA=21,LB=15,UST=G+KAT*KH;bool ko=sis=="kompozit",me=sis=="mesh",ka=sis=="kapakli",is=sis=="iskelet";
 // döşeme, tavan, kolon, çekirdek
 for(int k=0;k<=KAT;k++){F y=G+k*KH;box(V(-LA+.3f,y-.42f,-LB+.3f),V(-.32f,y-.04f,-.32f),BETON);if(k<KAT&&!is){box(V(-LA+.3f,y+2.92f,-LB+.3f),V(-.32f,y+2.95f,-.32f),TAVAN);}}
 box(V(-LA+1.6f,G-.9f,-LB+1.6f),V(-1.75f,G-.87f,-1.75f),TAVAN);
 for(F x=-1.9f;x>-LA;x-=6)for(F z=-1.9f;z>-LB;z-=6)box(V(x-.25f,0,z-.25f),V(x+.25f,UST,z+.25f),BETON);
 box(V(-15,0,-10),V(-7,UST+2.6f,-6),DUVAR);
 if(!is)for(int k=0;k<KAT;k++){F y=G+k*KH;for(int i=0;i<4;i++)if(h1(k,i,7)<.55f){F x=-3-i*4.5f;box(V(x-.06f,y,-5.5f),V(x+.06f,y+2.92f,-.7f),DUVAR);}for(int i=0;i<2;i++)if(h1(k,i,17)<.6f){F z=-4.5f-i*4.5f;box(V(-6,y,z-.06f),V(-.7f,y+2.92f,z+.06f),DUVAR);}
  for(int i=0;i<13;i++){F x=-1.8f-i*1.55f,z=-1.7f-h1(k,i,3)*2.6f;if(h1(k,i,8)<.7f){box(V(x-.65f,y+.70f,z-.35f),V(x+.65f,y+.74f,z+.35f),ESYA,k*50+i);box(V(x-.6f,y,z-.3f),V(x-.55f,y+.7f,z+.3f),ESYA,k*50+i);box(V(x+.55f,y,z-.3f),V(x+.6f,y+.7f,z+.3f),ESYA,k*50+i);box(V(x-.28f,y+.78f,z-.02f),V(x+.28f,y+1.12f,z),ESYA,k*50+i+1);box(V(x-.25f,y+.4f,z-.95f),V(x+.25f,y+1.02f,z-.85f),ESYA,k*50+i+2);}}}
 // zemin kat: 1,5 m içeride cam lobi
 for(int y=0;y<2;y++){F L=y?LB:LA;for(F s=1.5f;s<L-.1f;s+=3){F e=min(s+3,L);yb(y,s+.03f,.12f,-1.53f,e-.03f,G-.85f,-1.5f,CAM);yb(y,s-.03f,0,-1.62f,s+.03f,G-.85f,-1.42f,PROFIL);}yb(y,1.45f,0,-1.62f,L,.12f,-1.42f,PROFIL);yb(y,1.45f,2.9f,-1.6f,L,2.96f,-1.44f,PROFIL);}
 box(V(-LA,G-.86f,-LB),V(-.02f,G-.80f,-.02f),PROFIL); // saçak altı
 for(int y=0;y<2;y++)for(F s=.75f;s<(y?LB:LA);s+=1.5f)yb(y,s-.05f,G-.885f,-.80f,s+.05f,G-.861f,-.70f,LAMBA);
 if(!is)for(int y=0;y<2;y++){F L=y?LB:LA;int B=(int)(L/MO+.5f);
  // saçak alnı ve çatı parapeti
  if(!ko){yb(y,0,G-.80f,-.2f,L,G-.02f,0,LEVHA);if(ka||me)yb(y,0,UST+.02f,-.25f,L,UST+1.05f,0,SPANDREL);else for(int i=0;i<B;i++)yb(y,i*MO+(i?.009f:0),UST+.02f,-.25f,(i+1)*MO-.009f,UST+1.05f,.02f,LEVHA);yb(y,-.03f,UST+1.05f,-.35f,L,UST+1.12f,.04f,PROFIL);}
  for(int k=0;k<KAT;k++){F y0=G+k*KH;const F V0=2.85f;
   for(int i=0;i<B;i++){F s=i*MO,e=s+MO;bool dolu=ko&&((i%4==0&&i>0)||(i%4==3&&h1(k,i,y+40)<.35f));F D=ko?-.22f:0;
    if(!dolu){F g=.011f;yb(y,s+g,y0+g,D-.03f,e-g,y0+V0-g,D,CAM);if(h1(k*7+y,i,55)<.30f){F bh=V0*(.18f+.55f*h1(k,i,y+66));yb(y,s+.07f,y0+V0-bh,D-.27f,e-.07f,y0+V0-.03f,D-.265f,STOR);}}
    if(!ko){F g=.011f;yb(y,s+g,y0+V0+g,-.03f,e-g,y0+KH-g,0,SPANDREL);yb(y,s,y0+V0,-.10f,e,y0+KH,-.032f,DERZ);yb(y,s-.03f,y0,-.19f,s+.03f,y0+V0,-.034f,PROFIL);yb(y,s-.011f,y0,-.034f,s+.011f,y0+V0,-.012f,DERZ);yb(y,s,y0-.011f,-.034f,e,y0+.011f,-.012f,DERZ);}
    else{F j=.009f;yb(y,s+j,y0+V0,-.03f,e-j,y0+KH-.02f,.045f,LEVHA);yb(y,s,y0+V0+.01f,-.30f,e,y0+KH,-.031f,DERZ);yb(y,s+j,y0+KH-.02f,-.03f,e-j,y0+KH,.045f,PROFIL);if(dolu){yb(y,s+j,y0+.012f,-.03f,e-j,y0+V0-.018f,.045f,LEVHA);yb(y,s,y0,-.32f,e,y0+V0,-.031f,DERZ);}else{yb(y,s-.03f,y0,D-.12f,s+.03f,y0+V0,D+.03f,PROFIL);yb(y,s,y0,D-.1f,e,y0+.06f,D+.03f,PROFIL);yb(y,s,y0+V0-.06f,D-.1f,e,y0+V0,D+.03f,PROFIL);}}
    if(ka){yb(y,s-.03f,y0,0,s+.03f,y0+KH,.17f,PROFIL);yb(y,s,y0+V0-.03f,0,e,y0+V0+.03f,.07f,PROFIL);yb(y,s,y0-.03f,0,e,y0+.03f,.07f,PROFIL);}
    if(me){bool bos=h1(k,i/2,y*9+71)<.24f;if(!bos)yb(y,s+.02f-(i==0?.55f:0),y0-.02f,.55f,e-.02f,y0+KH-.06f,.556f,ORGU);yb(y,s-.025f,y0-.05f,.44f,s+.025f,y0+KH-.05f,.50f,PROFIL);}}
   if(me){yb(y,-.55f,y0-.08f,.40f,L,y0-.02f,.60f,PROFIL);yb(y,0,y0-.07f,0,.05f,y0-.03f,.45f,PROFIL);for(int i=1;i<B;i+=2)yb(y,i*MO-.02f,y0-.07f,0,i*MO+.02f,y0-.03f,.45f,PROFIL);}}
  if(me)yb(y,-.55f,UST-.06f,.40f,L,UST,.60f,PROFIL);
  if(ko){for(int i=0;i<B;i++){F s=i*MO,e=s+MO,j=.009f;yb(y,s+j,UST+.012f,-.25f,e-j,UST+1.1f,.045f,LEVHA);yb(y,s+j,G-.80f,-.2f,e-j,G-.02f,.045f,LEVHA);}yb(y,-.05f,UST+1.1f,-.35f,L,UST+1.15f,.06f,PROFIL);}}
 // köşe
 if(ko){for(int k=0;k<KAT;k++){F y0=G+k*KH;box(V(-.03f,y0+.012f,-.03f),V(.045f,y0+KH-.02f,.045f),LEVHA,k);}}
 else if(!is){box(V(-.10f,G,-.10f),V(-.012f,UST,-.012f),PROFIL);if(ka)box(V(-.03f,G,-.03f),V(.17f,UST,.17f),PROFIL);}
 box(V(-LA+1,UST,-LB+1),V(-.3f,UST+.25f,-.3f),BETON);
 if(!is){box(V(-LA,G,-LB-.1f),V(0,UST,-LB),DERZ);box(V(-LA-.1f,G,-LB),V(-LA,UST,0),DERZ);}}
void sahne(){box(V(-400,-1,-400),V(400,0,400),ZEMIN);bina();
 // peyzaj: alçak beton saksılar
 box(V(-17,0,5.6f),V(-9.5f,.45f,7.2f),BETON);box(V(4.6f,0,-13),V(6.2f,.45f,-7),BETON);
 R r(77);for(int i=0;i<9000;i++){bool a=i&1;V c=a?V(-16.8f+7.1f*r.u(),.45f,5.75f+1.3f*r.u()):V(4.75f+1.3f*r.u(),.45f,-12.8f+5.6f*r.u());V u=nrm(V(r.u()-.5f,1.6f,r.u()-.5f));F l=.25f+.35f*r.u();V w=nrm(cross(u,sph(r)))*.022f;tri(c-w,c+w,c+u*l,YAPRAK,i);}
 agac(-15,6.4f,8.6f,1);agac(-22,8.2f,9.2f,2);agac(5.4f,-11.5f,8.2f,3);agac(6.2f,-21,9,4);agac(-31,8.5f,8.8f,5);
 agac(-9,27,10,6);agac(-1,29,9,7);agac(-19,28,10,8);agac(28,1,10,9);agac(29,-9,9,10);agac(28,-19,10,11);agac(6.8f,-31,9,12);
 int s=1;for(int i=0;i<9;i++){F x=-62+i*15.5f,h=11+h1(i,1)*17;box(V(x,0,38+h1(i,2)*4),V(x+14.2f,h,58),SEHIR,s++);}
 for(int i=0;i<9;i++){F z=24-i*16.f,h=11+h1(i,5)*18;box(V(37+h1(i,6)*4,0,z),V(58,h,z-14.6f),SEHIR,s++);}
 for(int i=0;i<16;i++){F x=-150+i*13.f,h=9+h1(i,9)*20;box(V(x,0,-60-h1(i,3)*30),V(x+12,h,-100),SEHIR,s++);}
 for(int i=0;i<10;i++){F z=30-i*14.f,h=8+h1(i,12)*16;box(V(-52-h1(i,13)*14,0,z),V(-90,h,z-12.6f),SEHIR,s++);}
 for(int i=0;i<14;i++){F x=-190+i*24.f;box(V(x,0,-150),V(x+17,18+h1(i,21)*38,-175),SEHIR,s++);}}
int main(int c,char**v){sis=v[1];gece=!strcmp(v[2],"gece");int W=atoi(v[3]),HH=atoi(v[4]),S=atoi(v[5]);int TH=atoi(v[7]);sunC=V(1.0f,.92f,.80f)*8.6f;sahne();idx.resize(prims.size());for(size_t i=0;i<idx.size();i++)idx[i]=i;nodes.reserve(prims.size()*2+4);nodes.resize(1);build(0,0,idx.size());
 vector<F> out((size_t)W*HH*15);vector<uint8_t> mas((size_t)W*HH);
 V C(15.f,1.9f,26.f),fw=nrm(V(-.60f,0,-.80f)),rt=nrm(cross(fw,V(0,1,0))),up(0,1,0);F tx=.80f,ty=tx*HH/W,sh=.345f,shx=-.15f;if(getenv("KAM"))sscanf(getenv("KAM"),"%f,%f,%f,%f,%f,%f,%f",&C.x,&C.y,&C.z,&tx,&sh,&shx,&fw.x),fw=nrm(V(fw.x,0,-1)),rt=nrm(cross(fw,up)),ty=tx*HH/W;
 atomic<int> sat(0);vector<thread> th;for(int t=0;t<TH;t++)th.emplace_back([&]{int y;while((y=sat++)<HH)for(int x=0;x<W;x++){V L[3],A(0),NN(0);R r((uint64_t)y*W+x+1);for(int s=0;s<S;s++){F u=2*(x+r.u())/W-1,w=1-2*(y+r.u())/HH;V d=nrm(fw+rt*(u*tx+shx)+up*(w*ty+sh));V a(-1),n(0);iz(C,d,r,L,a,n,(((s*7)%S)+r.u())/S);if(a.x<0)a=V(0);A=A+a;NN=NN+n;}if(sis=="iskelet"){int m=0;for(int s=0;s<64;s++){F u=2*(x+r.u())/W-1,w=1-2*(y+r.u())/HH;H h;h.t=1e4;if(isect(C,nrm(fw+rt*(u*tx+shx)+up*(w*ty+sh)),h)){int mt=prims[h.p].mat;m+=mt==YAPRAK||mt==GOVDE;}}mas[(size_t)y*W+x]=min(255,m*4);}F*o=&out[((size_t)y*W+x)*15];F k=1.f/S;for(int j=0;j<3;j++)for(int i=0;i<3;i++)o[j*3+i]=L[j][i]*k;for(int i=0;i<3;i++){o[9+i]=A[i]*k;o[12+i]=NN[i]*k;}}});for(auto&t:th)t.join();
 FILE*f=fopen(v[6],"wb");fwrite(out.data(),4,out.size(),f);fclose(f);if(sis=="iskelet"){f=fopen((string(v[6])+".maske").c_str(),"wb");fwrite(mas.data(),1,mas.size(),f);fclose(f);}printf("%s %s: %zu parca\n",v[1],v[2],prims.size());}
