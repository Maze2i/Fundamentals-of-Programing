#include <iostream>
using namespace std;
struct triple{
    int x;
    int y;
    int nwd;
};

triple NWD_rek(int a,int b){
    if(a == 0) return (triple) {0,1,b};
    else if(b == 0) return (triple) {1,0,a};
    else{
        triple deeper = NWD_rek(b,a%b);
        return (triple) {deeper.y,deeper.x - ((a/b)*deeper.y), deeper.nwd};
    }
}
int main(){
    int z;
    cin >> z;
    while(z--){
        int a,b;
        cin >> a >> b;
        triple ans = NWD_rek(a,b);
        cout << ans.nwd << ' ' << ans.x << ' ' << ans.y << '\n';
        if ( b == 1) cout << "YES "<< 0 << '\n';   
        else if (ans.nwd % b == 1){
            int neg_a = (ans.x >= 0) ? ans.x%b : (ans.x % b)+b;
            cout << "YES " << neg_a << '\n';
        }
        else  cout << "NO\n";
    }
    return 0;
}