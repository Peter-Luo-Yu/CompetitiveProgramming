#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char*buf; static size_t bl, bp=0;
static inline void skip(){ while(bp<bl && (buf[bp]==' '||buf[bp]=='\n'||buf[bp]=='\r'||buf[bp]=='\t'||buf[bp]=='\v'||buf[bp]=='\f')) bp++; }
static inline ll readInt(){ skip(); ll x=0; while(bp<bl && buf[bp]>='0'&&buf[bp]<='9'){x=x*10+(buf[bp]-'0');bp++;} return x; }
static inline double readReal(){ skip(); ll ip=0; while(bp<bl && buf[bp]>='0'&&buf[bp]<='9'){ip=ip*10+(buf[bp]-'0');bp++;}
    double x=ip; if(bp<bl && buf[bp]=='.'){bp++; ll f=0,d=1; while(bp<bl && buf[bp]>='0'&&buf[bp]<='9'){f=f*10+(buf[bp]-'0');d*=10;bp++;} x+=(double)f/d;} return x; }

static uint64_t rs=88172645463325252ULL;
static inline uint64_t rng(){ rs^=rs<<7; rs^=rs>>9; return rs; }
static inline double rnd01(){ return (rng()>>11)*(1.0/9007199254740992.0); }

int N; ll L0, B;
vector<double> Qv; vector<ll> O, pin, pout;
vector<double> S, R;
vector<char> prec;
vector<int> lo, hi;
vector<vector<int>> outE, inE;
double Qsum;

static inline double Sg(int a,int b){ return (a<0||b<0)?0.0:S[a*N+b]; }
static inline double Rg(int a,int b){ return (a<0||b<0)?0.0:R[a*N+b]; }

bool validOrder(const vector<int>&p){
    if((int)p.size()!=N) return false;
    vector<int> pos(N,-1);
    for(int k=0;k<N;k++){ int a=p[k]; if(a<0||a>=N||pos[a]>=0) return false; pos[a]=k; if(k+1<lo[a]||k+1>hi[a]) return false; }
    for(int u=0;u<N;u++) for(int v:outE[u]) if(pos[u]>=pos[v]) return false;
    return true;
}
ll costOf(const vector<int>&p){ ll c=0,T=L0; for(int a:p){ c+=pin[a]*T+pout[a]*O[a]; T+=O[a]; } return c; }
double scoreOf(const vector<int>&p){
    double G=0,E=0; for(int k=0;k+1<N;k++){G+=S[p[k]*N+p[k+1]];E+=R[p[k]*N+p[k+1]];}
    double U=Qsum+100.0*(N-1); double q = U==0?1:(Qsum+G)/U;
    return 100*q*exp(-(double)costOf(p)/(double)B)*exp(-0.002*E);
}

// EDF construction; mode 0: cost-ratio tie-break, 1: random, 2: gain-greedy
vector<int> build(const vector<int>&tl,const vector<int>&th,int mode){
    vector<int> rem(N); for(int i=0;i<N;i++) rem[i]=inE[i].size();
    vector<char> used(N,0); vector<int> p; p.reserve(N);
    vector<double> rk(N); for(int i=0;i<N;i++) rk[i]=rnd01();
    for(int pos=1;pos<=N;pos++){
        int best=-1; bool bestOk=false; int prev=p.empty()?-1:p.back();
        for(int i=0;i<N;i++){
            if(used[i]||rem[i]) continue;
            bool ok = tl[i]<=pos;
            if(best<0){best=i;bestOk=ok;continue;}
            if(ok!=bestOk){ if(ok){best=i;bestOk=ok;} continue; }
            if(th[i]!=th[best]){ if(th[i]<th[best]){best=i;bestOk=ok;} continue; }
            bool better;
            if(mode==0) better = O[i]*pin[best] < O[best]*pin[i];
            else if(mode==1) better = rk[i]<rk[best];
            else better = Sg(prev,i) > Sg(prev,best);
            if(better){best=i;bestOk=ok;}
        }
        used[best]=1; p.push_back(best);
        for(int v:outE[best]) rem[v]--;
    }
    return p;
}

int main(){
    auto st=chrono::steady_clock::now();
    auto elapsed=[&](){return chrono::duration<double>(chrono::steady_clock::now()-st).count();};
    { size_t cap=1<<22; buf=(char*)malloc(cap); bl=0; size_t r;
      while((r=fread(buf+bl,1,cap-bl,stdin))>0){ bl+=r; if(bl==cap){cap*=2; buf=(char*)realloc(buf,cap);} } }
    N=readInt(); L0=readInt(); B=readInt();
    Qv.resize(N); O.resize(N); pin.resize(N); pout.resize(N);
    Qsum=0;
    for(int i=0;i<N;i++){ Qv[i]=readReal(); O[i]=readInt(); pin[i]=readInt(); pout[i]=readInt(); Qsum+=Qv[i]; }
    S.assign((size_t)N*N,0); R.assign((size_t)N*N,0);
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) S[i*N+j]=readReal();
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) R[i*N+j]=readReal();
    int M=readInt();
    prec.assign((size_t)N*N,0); outE.assign(N,{}); inE.assign(N,{});
    for(int e=0;e<M;e++){ int u=readInt()-1, v=readInt()-1; if(prec[u*N+v]) continue; prec[u*N+v]=1; outE[u].push_back(v); inE[v].push_back(u); }
    lo.resize(N); hi.resize(N);
    for(int i=0;i<N;i++){ lo[i]=readInt(); hi[i]=readInt(); }
    if(N==1){ printf("1\n"); return 0; }

    // tighten intervals through precedence
    vector<int> indeg(N,0), topo;
    for(int i=0;i<N;i++) indeg[i]=inE[i].size();
    { queue<int> q; for(int i=0;i<N;i++) if(!indeg[i]) q.push(i);
      while(!q.empty()){int u=q.front();q.pop();topo.push_back(u);for(int v:outE[u]) if(--indeg[v]==0) q.push(v);} }
    vector<int> tl=lo, th=hi;
    for(int u:topo) for(int v:outE[u]) tl[v]=max(tl[v],tl[u]+1);
    for(int k=N-1;k>=0;k--){int u=topo[k]; for(int v:outE[u]) th[u]=min(th[u],th[v]-1);}

    // candidate starts
    vector<int> p; bool pValid=false; ll pc=LLONG_MAX;
    for(int mode=0;mode<3;mode++){
        for(int rep=0;rep<(mode==1?20:1);rep++){
            vector<int> q=build(tl,th,mode);
            if(!validOrder(q)) continue;
            ll c=costOf(q);
            if(!pValid){p=q;pValid=true;pc=c;continue;}
            bool qin=c<=B, pin_=pc<=B;
            if(qin&&!pin_){p=q;pc=c;}
            else if(qin&&pin_){ if(scoreOf(q)>scoreOf(p)){p=q;pc=c;} }
            else if(!qin&&!pin_&&c<pc){p=q;pc=c;}
        }
    }
    if(!pValid) p=build(tl,th,0);

    ll cost=costOf(p);
    double G=0,E=0; for(int k=0;k+1<N;k++){ G+=S[p[k]*N+p[k+1]]; E+=R[p[k]*N+p[k+1]]; }
    const double Bd=(double)B;
    double PEN=30.0;
    auto Fval=[&](double g,double e,ll c)->double{ return log(max(Qsum+g,1e-12)) - (double)c/Bd - 0.002*e - (c>B? PEN*(double)(c-B)/Bd : 0.0); };
    double F=Fval(G,E,cost);
    vector<int> bestP=p; double bestF=-1e300;
    if(validOrder(p) && cost<=B) bestF=F;
    bool structOK = validOrder(p);

    // block move: block [i,i+L-1] moved to start at j
    ll dC; double dG,dE;
    auto evalMove=[&](int i,int L,int j)->bool{
        for(int t=0;t<L;t++){ int x=p[i+t]; int np=j+t+1; if(np<lo[x]||np>hi[x]) return false; }
        ll sOb=0,sPb=0,sOj=0,sPj=0;
        for(int t=0;t<L;t++){ sOb+=O[p[i+t]]; sPb+=pin[p[i+t]]; }
        int a,b,c,d,l=p[i],r=p[i+L-1];
        if(j>i){
            for(int k=i+L;k<=j+L-1;k++){ int y=p[k];
                if(k+1-L<lo[y]) return false;
                for(int t=0;t<L;t++) if(prec[p[i+t]*N+y]) return false;
                sOj+=O[y]; sPj+=pin[y]; }
            dC = sOj*sPb - sOb*sPj;
            a=i>0?p[i-1]:-1; b=p[i+L]; c=p[j+L-1]; d=j+L<N?p[j+L]:-1;
        } else {
            for(int k=j;k<i;k++){ int y=p[k];
                if(k+1+L>hi[y]) return false;
                for(int t=0;t<L;t++) if(prec[y*N+p[i+t]]) return false;
                sOj+=O[y]; sPj+=pin[y]; }
            dC = sOb*sPj - sOj*sPb;
            a=p[i-1]; b=i+L<N?p[i+L]:-1; c=j>0?p[j-1]:-1; d=p[j];
        }
        dG=-Sg(a,l)-Sg(r,b)-Sg(c,d)+Sg(a,b)+Sg(c,l)+Sg(r,d);
        dE=-Rg(a,l)-Rg(r,b)-Rg(c,d)+Rg(a,b)+Rg(c,l)+Rg(r,d);
        return true;
    };
    static int tmp[512];
    auto applyMove=[&](int i,int L,int j){
        for(int t=0;t<L;t++) tmp[t]=p[i+t];
        if(j>i){ for(int k=i;k<j;k++) p[k]=p[k+L]; }
        else { for(int k=i+L-1;k>=j+L;k--) p[k]=p[k-L]; }
        for(int t=0;t<L;t++) p[j+t]=tmp[t];
    };
    auto evalSwap=[&](int i,int j)->bool{ // i<j
        int x=p[i], y=p[j];
        if(j+1<lo[x]||j+1>hi[x]||i+1<lo[y]||i+1>hi[y]) return false;
        if(prec[x*N+y]) return false;
        ll sO=0,sP=0;
        for(int k=i+1;k<j;k++){ int z=p[k]; if(prec[x*N+z]||prec[z*N+y]) return false; sO+=O[z]; sP+=pin[z]; }
        dC = sO*pin[x]-O[x]*sP + O[y]*sP - sO*pin[y] + O[y]*pin[x]-O[x]*pin[y];
        int a=i>0?p[i-1]:-1, d=j+1<N?p[j+1]:-1;
        if(j==i+1){
            dG=-Sg(a,x)-Sg(x,y)-Sg(y,d)+Sg(a,y)+Sg(y,x)+Sg(x,d);
            dE=-Rg(a,x)-Rg(x,y)-Rg(y,d)+Rg(a,y)+Rg(y,x)+Rg(x,d);
        } else {
            int b=p[i+1], c=p[j-1];
            dG=-Sg(a,x)-Sg(x,b)-Sg(c,y)-Sg(y,d)+Sg(a,y)+Sg(y,b)+Sg(c,x)+Sg(x,d);
            dE=-Rg(a,x)-Rg(x,b)-Rg(c,y)-Rg(y,d)+Rg(a,y)+Rg(y,b)+Rg(c,x)+Rg(x,d);
        }
        return true;
    };

    int type,mi,mL,mj;
    auto pickMove=[&]()->bool{
        double u=rnd01();
        if(u<0.15){
            type=1; int i=rng()%N, j;
            if(rng()&1){ int D=min(N-1,8); j=i+1+(int)(rng()%D); } else j=rng()%N;
            if(j>=N||j==i) return false;
            if(i>j) swap(i,j);
            mi=i; mj=j; return evalSwap(i,j);
        }
        type=0;
        int L = (u<0.75)?1:(u<0.9?2:3);
        if(L>=N) L=1;
        int i=rng()%(N-L+1), j;
        int lim=N-L;
        if(rng()&1){ int D=min(lim,12); if(D<=0) return false; int off=(int)(rng()%(2*D+1))-D; j=i+off; }
        else j=rng()%(lim+1);
        if(j<0||j>lim||j==i) return false;
        mi=i; mL=L; mj=j; return evalMove(i,L,j);
    };

    if(!structOK){
        string s; for(int k=0;k<N;k++){ s+=to_string(p[k]+1); s+=(k+1<N?' ':'\n'); } fputs(s.c_str(),stdout); return 0;
    }

    // temperature calibration
    double sum=0; int cnt=0;
    for(int t=0;t<5000;t++){ if(!pickMove()) continue;
        double nF=Fval(G+dG,E+dE,cost+dC); double dd=fabs(nF-F); if(dd>0){sum+=dd; cnt++;} }
    double T0 = cnt? max(sum/cnt*0.5,1e-8):1e-5;
    double T1 = T0*1e-2;
    const double TL=4.5;
    double tStart=elapsed(), T=T0;
    long long it=0;
    while(true){
        if((it&255)==0){
            double el=elapsed(); if(el>TL) break;
            double fr=(el-tStart)/(TL-tStart); T=T0*pow(T1/T0,fr);
            if((it&((1<<16)-1))==0){
                G=0;E=0; for(int k=0;k+1<N;k++){ G+=S[p[k]*N+p[k+1]]; E+=R[p[k]*N+p[k+1]]; }
                F=Fval(G,E,cost);
            }
        }
        it++;
        if(!pickMove()) continue;
        ll nc=cost+dC; double nG=G+dG, nE=E+dE;
        double nF=Fval(nG,nE,nc);
        double d=nF-F;
        if(d>=0 || rnd01()<exp(d/T)){
            if(type==0) applyMove(mi,mL,mj); else swap(p[mi],p[mj]);
            cost=nc; G=nG; E=nE; F=nF;
            if(cost<=B && F>bestF+1e-12){ bestF=F; bestP=p; }
        }
    }
    const vector<int>& res = (bestF>-1e299)?bestP:p;
    string s; s.reserve(N*5);
    for(int k=0;k<N;k++){ s+=to_string(res[k]+1); s+=(k+1<N?' ':'\n'); }
    fputs(s.c_str(),stdout);
    return 0;
}
