/*      
────────────────────────────
░░░░░░░░░░░░░░░░░░░░░░░░
Dad is watching over--->
░░░░░░░░░░░░░░░░░░░░░░░░
────────────────────────────
    
Leetcode- @Prahlad_07
*/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define F first
#define S second
#define pb push_back
#define pii pair<int,int>
#define vpi vector<pii>
#define arr3 array<int,3>
#define rep(i,n) for(int i=0;i<(n);++i)
#define mem(a,b) memset(a,b,sizeof(a))
#define nl "\n"

int m,n,L;
string g[15];
int vis[15][15][2];
int dr[]={-1,1,0,0}, dc[]={0,0,-1,1};

bool ok(int r,int c){ return r>=0&&r<m&&c>=0&&c<n&&g[r][c]!='B'; }

bool can(int r,int c,int o){
    if(!ok(r,c)) return 0;
    if(o==0){ rep(i,L) if(!ok(r,c+i)) return 0; }
    else rep(i,L) if(!ok(r+i,c)) return 0;
    return 1;
}

bool sq(int r,int c){
    rep(i,L) rep(j,L) if(!ok(r+i,c+j)) return 0;
    return 1;
}

void rot(queue<arr3>&q,int r,int c,int no,int d){
    if(vis[r][c][no]==-1){
        vis[r][c][no]=d+1;
        q.push({r,c,no});
        //cout<<"Rotate to ("<<r<<","<<c<<") orient="<<no<<" dist="<<d+1<<nl;
    }
}

void hrot(queue<arr3>&q,int r,int c,int o,int d){
    vpi p;
    if(o==0){
        if(sq(r,c)) p.pb({r,c}),p.pb({r,c+L-1});
        if(sq(r-L+1,c)) p.pb({r-L+1,c}),p.pb({r-L+1,c+L-1});
        for(auto&x:p) rot(q,x.F,x.S,1,d);
    }else{
        if(sq(r,c)) p.pb({r,c}),p.pb({r+L-1,c});
        if(sq(r,c-L+1)) p.pb({r,c-L+1}),p.pb({r+L-1,c-L+1});
        for(auto&x:p) rot(q,x.F,x.S,0,d);
    }
}

int bfs(int sr,int sc,int so,int tr,int tc,int to){
    mem(vis,-1);
    queue<arr3>q; q.push({sr,sc,so});
    vis[sr][sc][so]=0;
    //cout<<"Start BFS from ("<<sr<<","<<sc<<") orient="<<so<<nl;

    while(!q.empty()){
        auto cur=q.front(); q.pop();
        int r=cur[0], c=cur[1], o=cur[2];
        int d=vis[r][c][o];

        //cout<<"At ("<<r<<","<<c<<") o="<<o<<" d="<<d<<nl;

        if(r==tr && c==tc && o==to) return d;

        rep(i,4){
            int nr=r+dr[i], nc=c+dc[i];
            if(can(nr,nc,o) && vis[nr][nc][o]==-1){
                vis[nr][nc][o]=d+1;
                q.push({nr,nc,o});
                //cout<<" Move -> ("<<nr<<","<<nc<<") o="<<o<<" dist="<<d+1<<nl;
            }
        }

        hrot(q,r,c,o,d);
    }
    return -1;
}

arr3 pos(char ch){
    rep(i,m) rep(j,n) if(g[i][j]==ch){
        int o=0,len=0,r=i,c=j;
        if(j+1<n && g[i][j+1]==ch){
            while(j<n && g[i][j]==ch) len++,j++;
        } else {
            o=1; while(i<m && g[i][j]==ch) len++,i++;
        }
        if(ch=='l') L=len;
        //cout<<"Found "<<ch<<" len="<<len<<" ("<<r<<","<<c<<") o="<<o<<nl;
        return {r,c,o};
    }
    return {-1,-1,-1};
}
void _RusHErrr(){
    /*
    ॐ कृष्णाय वासुदेवाय हरये परमात्मने प्रणतः
    क्लेशनाशाय गोविन्दाय नमो नमः॥
    */
    cin>>m>>n;
    rep(i,m)cin>>g[i];
    auto s=pos('l'),t=pos('L');
    int ans=bfs(s[0],s[1],s[2],t[0],t[1],t[2]);
    if(ans==-1)cout<<"Impossible\n";else cout<<ans<<nl;
}

int32_t main(){
    //     #ifndef ONLINE_JUDGE
//     freopen("input.txt", "r", stdin);
//     freopen("output.txt", "w", stdout);
//     #endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    _RusHErrr();
}
