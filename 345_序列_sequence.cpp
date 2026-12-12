#include<bits/stdc++.h>
#define int long long
#define lson pos*2
#define rson pos*2+1
using namespace std;
const int N=5e5+5;
struct node{
	int l,r,val,lazy,len;
}tree[N*4];
int a[N],n,m;
void down(int l,int r,int pos){
	if(tree[pos].lazy){
		int mid=(l+r)>>1;
		tree[lson].val+=tree[pos].lazy*(mid-l+1);
		tree[lson].lazy+=tree[pos].lazy;
		tree[rson].val+=tree[pos].lazy*(r-mid);
		tree[rson].lazy+=tree[pos].lazy;
		tree[pos].lazy=0;
	}
}
void up(int pos){
	tree[pos].val=tree[lson].val+tree[rson].val;
}
void init(int l,int r,int pos){
	if(l==r){
		tree[pos].val=a[l];
		return;
	}
	int mid=(l+r)>>1;
	init(l,mid,lson);
	init(mid+1,r,rson);
	up(pos);
}
void rng_add(int l,int r,int ll,int rr,int pos,int k){
	if(ll<=l&&r<=rr){
		tree[pos].val+=k*(r-l+1);
		tree[pos].lazy+=k;
		return;
	}
	int mid=(l+r)>>1;
	down(l,r,pos);
	if(ll<=mid){rng_add(l,mid,ll,rr,lson,k);}
	if(rr>mid){rng_add(mid+1,r,ll,rr,rson,k);}
	up(pos);
}
int rng_sum(int l,int r,int ll,int rr,int pos){
	if(ll<=l&&r<=rr){return tree[pos].val;}
	int mid=(l+r)>>1,ans=0;
	down(l,r,pos);
	if(ll<=mid){ans+=rng_sum(l,mid,ll,rr,lson);}
	if(rr>mid){ans+=rng_sum(mid+1,r,ll,rr,rson);}
	up(pos);
	return ans;
}
signed main(){
    freopen("sequence.in", "r", stdin);
    freopen("sequence.out", "w", stdout);
    scanf("%lld%lld",&n,&m);
    init(1,n,1);
    for(int i=1,l,r,s,e;i<=m;i++){
        scanf("%lld%lld%lld%lld",&l,&r,&s,&e);
        int d=(e-s)/(r-l);
        rng_add(1,n,l,l,1,s);
        if(l+1<=r){rng_add(1,n,l+1,r,1,d);}
        if(r+1<=n){rng_add(1,n,r+1,r+1,1,-e);}
    }
    int ans=rng_sum(1,n,1,1,1);
    for(int i=2;i<=n;i++){
        ans^=rng_sum(1,n,1,i,1);
    }
    printf("%lld",ans);
    return 0;
}

// @pid 345 @lang cc.cc14o2