#include <iostream>
using namespace std;


/*class Solution
{
public:
    int mySqrt(int x) 
    {
        int i;
        for( i=0;i<x;i++)
        {
            if(i*i<=x && (i+1)*(i+1)>x)
              {
                  break;
              }
        }

        return i;
    }
};这种方法只能应对较小的x值，x值一旦超过46340就会出现整数溢出的问题*/


class Solution {
public:
    int mySqrt(int x) {
        if (x == 0) return 0;

        int left = 1, right = x;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            long long square = (long long)mid * mid;  // 防止溢出（可选）

            if (square == x) {//用乘法来判度是为了防止后面用出发的时候碰到right或者left为0的情况，那样会直接报错
                return mid;
            } else if (square < x) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return right;  // 返回 floor(sqrt(x))
    }
};

int main() {
    Solution sol;
    int x = 8;
    cout << "The square root of " << x << " is approximately " << sol.mySqrt(x) << endl;
    return 0;
}