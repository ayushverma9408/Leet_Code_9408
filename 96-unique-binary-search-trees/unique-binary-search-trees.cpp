class Solution {
public:
long long Catalyn_Num(int n){
    if(n==1)return 1;
    return Catalyn_Num(n-1)*2*(2*n-1)/(n+1);
}
    int numTrees(int n) {
        return (int)Catalyn_Num(n);
    }
};