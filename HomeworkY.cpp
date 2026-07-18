#include<cstdio>
#include<iostream>
#include<algorithm>
#include<cstring>
#include<ctime> 
using namespace std;
#define N 10010000
long long n,tot,root,vis[N];
long double lam[N],num[N];
struct fun
{
	pair<long double,long long>key;
	long long l,r,pri,siz;
}t[N];
inline long long read()
{
	long long wjl=0,jia=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		if(ch=='-')jia*=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9')
	{
		wjl=(wjl<<1)+(wjl<<3)+(ch^48);
		ch=getchar();
	}
	return wjl*jia; 
}
inline void pushup(long long p)
{
	t[p].siz=t[t[p].l].siz+t[t[p].r].siz+1;
}
inline void add(long double x,long long id)
{
	t[++tot].key=make_pair(x,id);
	t[tot].l=t[tot].r=0;
	t[tot].siz=1;
	t[tot].pri=rand();
}
void Spilt(long long u,pair<long double,long long> x,long long &L,long long &R)
{
	if(u==0)
	{
		L=R=0;
		return ;
	}
	if(t[u].key<=x)
	{
		L=u;
		Spilt(t[u].r,x,t[u].r,R);
	}
	else 
	{
		R=u;
		Spilt(t[u].l,x,L,t[u].l);
	}
	pushup(u);
}
long long Merge(long long L,long long R)
{
	if(L==0||R==0)return L+R;
	if(t[L].pri>=t[R].pri)
	{
		t[L].r=Merge(t[L].r,R);
		pushup(L);
		return L; 
	}
	else
	{
		t[R].l=Merge(L,t[R].l);
		pushup(R);
		return R;
	 } 
}
long long kth(long long u,long long x)
{
	if(t[t[u].l].siz+1==x)return u;
	if(t[t[u].l].siz>=x)return kth(t[u].l,x);
	return kth(t[u].r,x-t[t[u].l].siz-1);
}
inline void del(long double x,long long id)
{
	long long L,R,p;
	Spilt(root,make_pair(x,id),L,R);
	Spilt(L,make_pair(x,id-1),L,p);
	long long aa=Merge(t[p].l,t[p].r);
	root=Merge(Merge(L,aa),R);
}
inline void ins(long double x,long long id)
{
	long long L,R; 
	Spilt(root,make_pair(x,id),L,R);
	add(x,id);
	long long L1=Merge(L,tot);
	root=Merge(L1,R);
}
void topk(long long u,long long k,long long &cnt)
{
	if(u==0||cnt>=k)return;
	topk(t[u].l,k,cnt);
	if(cnt>=k)return;
	if(cnt)printf(" ");
	printf("%lld",t[u].key.second);
	cnt++;
	topk(t[u].r,k,cnt);
}
int main ()
{
	freopen("test.in","r",stdin);
	freopen("test.out","w",stdout);
	scanf("%Lf",&lam[1]);
	n=read();
	lam[0]=1.0;
	for(int i=2;i<N;i++)lam[i]=lam[i-1]*lam[1];
	for(long long i=1;i<=n;i++)
	{
		long long tt=read();
		string c;
		cin>>c;
		long long x=read(); 
		if(c=="POST")
		{
			if(vis[x]==1)del(-num[x],x);
			vis[x]=1;
			num[x]+=1/lam[tt];
			ins(-num[x],x);
		}
		if(c=="LIKE")
		{
			if(vis[x]==1)del(-num[x],x);
			vis[x]=1;
			num[x]+=2/lam[tt];
			ins(-num[x],x);
		}	
		if(c=="COMMENT")
		{
			if(vis[x]==1)del(-num[x],x);
			vis[x]=1;
			num[x]+=3/lam[tt];
			ins(-num[x],x);
		}
		if(c=="SHARE")
		{
			if(vis[x]==1)del(-num[x],x);
			vis[x]=1;
			num[x]+=5/lam[tt];
			ins(-num[x],x);
		}
		if(c=="QUERY")
		{
			long long m=min(x,t[root].siz);
			long long cnt=0;
			topk(root,m,cnt);
			printf("\n");
		}
		if(c=="RANK")
		{
			if(!vis[x])printf("-1\n");
			else
			{
				long long L,R;
				Spilt(root,make_pair(-num[x],x-1),L,R);
				printf("%lld\n",t[L].siz+1);
				root=Merge(L,R);
			}
		}
		if(c=="SCORE")printf("%.3Lf\n",num[x]*lam[tt]);
	}
	return 0;
}
