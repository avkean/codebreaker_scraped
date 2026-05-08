//https://blog.csdn.net/a_forever_dream/article/details/109784859
//higher chinese failing T-T

#include <bits/stdc++.h>
#define off 200
using namespace std;
typedef long long int ll;

//dp[i][j][r][s][t][flag]
// number of digits
// j-ith digit
// r- overflow val of multiplied (j*k)/10
// s-sum of digits
// t- digits of multiplied (j*k)%10
// flag- if orginal number is over N

// r+t = kx
// for f(x) = f(kx)
// s = r+t
// s-t = r

// dp[i][r][d=s-t][flag]

ll N,K;
ll dp[20][1005][405][2];

ll c[20],cn=0;
ll ans = 0;

int main(){
/*
随命运展我们会同时前面
未脱离黑暗我们仍需要直面
拨开无望的阴霾
心灵着不用语言
梦是终点出发程追赶

如果被肤浅
遮蔽了视线
眼前不了解
闯出边界亲眼所见

Heads up!
轨迹已划过　深谷幽暗  山川  荒原
To dawn
歌声响起　梦延续无限
Heads up!
轨道在运转
横越过旷野的雾霭
We run
向前

惧怕伴随困境　驻守地仍不变 
呼吸融入坚定　曙光依稀可见
穿越过风的阻拦
只为寻一个答案
挣脱枷锁　新生破茧

Heads up!
轨迹已划过　深谷幽暗  山川  荒原
To dawn
歌声响起　梦延续无限
Heads up!
轨道在运转
横越过旷野的雾霭
We run
向前

Heads up! 
紧跟着节奏　奔向在咫尺的终点
It comes!
我们的乐园　曙光已重现
Heads up!
命运歌唱着
留在深处的秘密和呢喃
希望
点燃 

挣脱牢笼　我们在星空下追赶
面对主宰　我们向前
*/



	scanf("%lld%lld",&N,&K);

	while(N){
		c[++cn] = N%10;
		N /= 10;
	}
	for(int i=0;i<=9;i++) dp[1][i*K/10][i-i*K%10+off][i<=c[1]]++;

	for(int i=2;i<=cn;i++) for(int j=0;j<10;j++){
		for(int r=0;r<1000;r++){
			for(int d=0;d<=2*off;d++){
				ll R = r%10+j*K%10,G=r/10+j*K/10;
				if(R>9){
					R -= 10;
					G++;
				}
				ll D = d+j-R;
				if(D<0 || D>2*off) continue;
				if(j!=c[i]){
					dp[i][G][D][j<c[i]] += dp[i-1][r][d][0]+dp[i-1][r][d][1];
				}
				else{
					dp[i][G][D][0] += dp[i-1][r][d][0];
					dp[i][G][D][1] += dp[i-1][r][d][1];
				}
			}
		}
	}

	for(int r=0;r<900;r++){
		ll p = r/100+r/10%10+r%10;
		ans += dp[cn][r][p+off][1];
	}
	printf("%lld\n",ans-1);
}