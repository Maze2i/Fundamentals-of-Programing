#include <iostream>
using namespace std;
int bin_add(int a, int b){
    int temp;
    while(b!=0){
        temp = a^b;
        b = a&b;
        b<<=1;
        a = temp;
    }
    return a;
}
int bin_mult(int a,int b){
    int first;
    int ans = 0;
    while(b!=0){
        first = b&1;
        if (first) ans = bin_add(ans,a);
        a <<= 1;
        b >>= 1;
    }
    return ans;
}
int NWD_rek(int a,int b){
    int fa = a&1;
    int fb = b&1;
    if(a == 0 || b == 0){
        int non_zero = a > b ? a : b;
        return non_zero;
    }
    else if(fa == 0 && fb == 0){
        return NWD_rek(a>>1,b>>1)<<1;
    }
    else if(fa == 0 && fb == 1){
        return NWD_rek(a>>1,b);
    }
    else if(fa == 1 && fb == 0){
        return NWD_rek(a,b>>1);
    }
    else if(fa == 1 && fb == 1){
        int max = a > b ? a : b;
        int min = a > b ? b : a;
        a = min;
        b = max - min;
        return NWD_rek(a,b>>1);
    }
    return NWD_rek(a,b);
}

int main(){
    int z;
    cin >> z;
    while(z--){
        int a,b;
        cin >> a >> b;
        int ans = NWD_rek(a,b);
        cout << ans << '\n';
    }
    return 0;
}