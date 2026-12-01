class Solution {
public:
    double rec(double x, int n){
        
        if(n == 0) return 1;
        if(n == 1) return x;
        
        double temp = rec(x,n/2);
        temp *= temp;

        if(n % 2 == 0) return  temp;
        return x * temp;
        
    }
    double myPow(double x, int n) {
        
        if(x == 0) return 0;
        
        double ans = 1;
        int flag = n < 0 ? 1 : 0;

        ans = rec(x,abs(n));

        if(flag == 1) return 1 /  ans;
        else return ans;
    }
};
