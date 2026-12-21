#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
 
int mod(int a, int b){
    return ((a%b) + b)%b;
}
 
// implement spf
 
vector<ll> spf;
 
ll gcdExtended(ll a, ll b, ll* x, ll* y)
{
    if (a == 0) {
        *x = 0, *y = 1;
        return b;
    }
 
    // To store results of recursive call
    ll x1, y1;
    ll gcd = gcdExtended(b % a, a, &x1, &y1);
 
    // Update x and y using results of recursive call
    *x = y1 - (b / a) * x1;
    *y = x1;
 
    return gcd;
}
 
ll modInverse(ll n, ll m)
{
    ll x, y;
    ll g = gcdExtended(n, m, &x, &y);
    if (g != 1)
        return -1;
    else {
 
        // m is added to handle negative x
        ll res = (x % m + m) % m;
        return res;
    }
}
 
struct Congruence {
    long long a, m;
};
 
long long chinese_remainder_theorem(vector<pair<ll,ll>>& in) {
    vector<Congruence> congruences;
    for(auto c:in){
        struct Congruence temp = {c.first,c.second};
        congruences.push_back(temp);
    }
    long long M = 1;
    for (auto const& congruence : congruences) {
        M *= congruence.m;
    }
 
    long long solution = 0;
    for (auto const& congruence : congruences) {
        long long a_i = congruence.a;
        long long M_i = M / congruence.m;
        long long N_i = modInverse(M_i, congruence.m);
        solution = (solution + a_i * M_i % M * N_i) % M;
    }
    return solution;
}
 
pair<ll,ll> solve(ll a, ll w, ll endx){
    ll gcd1 = gcd(2LL*w,endx);
    if((a!=0)&&a%gcd1!=0){
        // not possible
        return {-1,-1};
    } else {
        a=a/gcd1;
        ll W = (2LL*w)/gcd1;
        endx = endx/gcd1;
        // a + k.endx = WM, period = W
        // k.endx = W-a mod W
        ll k = (W-a)*modInverse(endx,W);
        k=k%W;
        return {k,W};
    }
}
 
 
 
 
// void normalise(vector<int> &v,int &w,int &h){
//     if (mod(v[0],2*w)==0){
//         v[0]=0;
//     }
//     if (mod(v[1],2*h)==0){
//         v[1]=0;
//     }
// }
 
void checkorigin(vector<int> post,int& count, int &w, int &h){
    if (post[0]%(2*w)==0 && post[1]%(2*h)==0){
        count = count+1;
        //cout << "found origin" << endl;
    }
}
 
int main(){
    int t;
    cin >> t;
    spf.assign(2000001,0);
    spf[1]=1;
    for(ll i=2;i<2000001;i++){
        if(spf[i]==0){
            spf[i]=i;
            for(ll j=i*i;j<=2000000;j+=i){
                if(spf[j]==0)spf[j]=i;
            }
        }
    }
    for (int i=0;i<t;i++){
        int n,k,w,h;
        cin >> n >> k >> w >> h;
        string seq;
        cin >> seq;
        ll times=0;
        vector<int> maxpos = {w,h};
        vector<int> pos = {0,0};
        vector<vector<int>> location = {};
        vector<int> timestamp = {};
        vector<int> endpos = {0,0};
        for (char a:seq){
                if (a=='R'){
                    pos[0]=pos[0]+1;
                } else if (a=='L'){
                    pos[0]=pos[0]-1;
                } else if (a=='U') {
                    pos[1]=pos[1]+1;
                } else {
                    pos[1]=pos[1]-1;
                }
                //cout << pos[0] << " " << pos[1] << " " << a << endl;
            }
        endpos={mod(pos[0],2*w),mod(pos[1],2*h)};;
        pos={0,0};
 
        // kth iter = {a+k.endx,b+k.endy}, find first occurence first 
        // a+k.endx = 2wM, endx and 2w are coprime reducible, period = 2w, initial is brute = O(2w)
        for (int j=1;j<=1;j++){
            for (char a:seq){
                if (a=='R'){
                    pos[0]=pos[0]+1;
                } else if (a=='L'){
                    pos[0]=pos[0]-1;
                } else if (a=='U') {
                    pos[1]=pos[1]+1;
                } else {
                    pos[1]=pos[1]-1;
                }
                pos[0] = mod(pos[0],2*w);
                pos[1] = mod(pos[1],2*h);
                vector<pair<ll,ll>> v;
                v.push_back(solve(pos[0],w,endpos[0]));
                v.push_back(solve(pos[1],h,endpos[1]));
                if(v[0].second==-1 || v[1].second==-1)continue;
                ll freq = (v[0].second*v[1].second)/gcd(v[0].second,v[1].second);
                vector<pair<ll,ll>> solve_mod;
                bool flag = true;
                ll lcm = freq;
                while(lcm>1){
                    ll v0=v[0].second,v1=v[1].second;
                    ll smallfactor = (gcd(lcm,v0)>1) ? spf[gcd(lcm,v0)] : spf[gcd(lcm,v1)];
                    ll bigfactor = 1;
                    int cnt=0;
                    int cnt1=0,cnt0=0;
                    
                    ll bf1=1,bf0=1;
                    while(lcm%smallfactor==0){
                        lcm=lcm/smallfactor;
                        cnt++;
                        bigfactor*=smallfactor;
                    }
                    while(v0%smallfactor==0){
                        v0=v0/smallfactor;cnt0++;bf0*=smallfactor;
                    }
                    while(v1%smallfactor==0){
                        v1=v1/smallfactor;cnt1++;bf1*=smallfactor;
                    }
                    ll r0 = v[0].first%bf0;
                    ll r1 = v[1].first%bf1;
                    if(bf0==bf1){
                        if(r0!=r1){flag=false;break;}
                    } else if(bf0<bf1){
                        r1=r1%bf0;
                        if(r0!=r1){flag=false;break;}
                    } else {
                        swap(r1,r0);swap(bf1,bf0);
                        r1=r1%bf0;
                        if(r0!=r1){flag=false;break;}
                        swap(bf0,bf1);
                    }
                    if(bf0>bf1)solve_mod.push_back({v[0].first%bf0,bigfactor});
                    else solve_mod.push_back({v[1].first%bf1,bigfactor});
                }
                if(flag){
                    ll mink = chinese_remainder_theorem(solve_mod);
                    if(mink<=k-1) times += (k-1-mink)/freq + 1;
                }
                // mink, mink+freq, ... from 1 to k values
                // mink + (cnt-1)*freq <= k
                // cnt<=((k-mink)/freq)+1
 
 
                // deal with commons
            }
        } 
        cout << times << endl;
 
    }
    
 
}