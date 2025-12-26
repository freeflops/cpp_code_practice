#include<iostream>
#include<vector>
#include<algorithm>


//dp问题能不递归坚决不要递归，最简单的递归问题数量超过10造成的堆栈开销都离谱得很，跟dp思想背道而驰了

class Solution {
public:
    long long uniquePaths(int m, int n) {//m是列，n是行
       int i=m+n-2;//移动的总次数
        int j=std::min(m-1,n-1);//行列中较小的那个，节省时间成本
        //return func(i)/(func(j)*func(i-j));这步是一开始的做法，逻辑其实没问题，组合数阶乘解决排列问题是经典数学做法
        //问题是没考虑堆栈时间开销，测试的时候i=80直接就溢出了连个结果都没有
       
       
       long long res=1;//动态规划组合数就从定义开始推
       for(int k=1;k<=j;k++)//C(n,m)=C(n，m-1)*（n-k+1)/k)
       {
           res=res*(i-k+1)/k;//组合数递推逻辑
       }
       return res;//用long long，用int的话碰见k有点大还是要溢出



    }



// private:

//     int func(int n)//阶乘
//     {
//         if(n<=1)
//         {
//             return 1;
//         }
//         else{
//             return n*func(n-1);
//         }
//     }

};

int main()
{
    Solution s;
    std::cout<<s.uniquePaths(80,2)<<std::endl;
    return 0;
}