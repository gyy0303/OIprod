#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+5;
int n,a[N],l[N],r[N],ans;
signed main(){
    freopen("sum.in","r",stdin);
    freopen("sum.out","w",stdout);
    scanf("%lld",&n);
    memset(l,-0x3f,sizeof(l));
    memset(r,-0x3f,sizeof(r));
    l[0]=r[n+1]=0;
    int cur=0;
    for(int i=1;i<=n;i++){
        scanf("%lld",&a[i]);
        cur=max(a[i],cur+a[i]);
        l[i]=max(l[i-1],cur);
    }
    cur=0;
    for(int i=n;i>=1;i--){
        cur=max(a[i],cur+a[i]);
        r[i]=max(r[i+1],cur);
    }
    for(int i=1;i<=n;i++){
        ans=max(ans,l[i]+r[i+1]);
    }
    printf("%lld",ans);
    return 0;
}

// @pid 344 @lang cc.cc14o2
