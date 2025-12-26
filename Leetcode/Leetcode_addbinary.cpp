#include<iostream>
#include<string>    
#include<algorithm>
using namespace std;

//这道题把字符正着处理会相当麻烦，反着处理会简单很多，最低位下标从0开始循环处理条件就简单很多，结果再反转回来就行了
//比较关键的思想是要明白每一位相加后的二进制处理是怎样的，要考虑进位问题，每一位的处理实际上是a[i]+b[i]+carry
//结果是sum，然后结果位是sum%2，新的进位是sum/2，这个是十进制转二进制的基本思想，想不到的话就麻烦了
//新的进位再下一次循环中首先赋值给sum，这地方千万不能用加上carry的写法，你不能保证sum在上一次循环完之后还是0


class Solution
{
public:
    string addBinary(string a, string b) 
    {
        reverse(a.begin(),a.end());
        reverse(b.begin(),b.end());
        string result="";
        int carry=0;//当前进位情况
        int sum=0;//当前十进制相加结果
        int i=0;
        while(i<a.length()||i<b.length()||carry)//当任一字符串未遍历完或有进位时继续循环
        {
            int sum=carry;
            if(i<a.length())
            {
                sum+=a[i]-'0';//将字符转换为整数并相加
            }   
            if(i<b.length())
            {
                sum+=b[i]-'0';//将字符转换为整数并相加
            }
            result+=(sum%2+'0');
            carry=sum/2;//更新进位情况
            i++;
        }
        reverse(result.begin(),result.end());
        return result; //去掉开头多余的空格
    }
};

int main()
{
    Solution sol;
    string a = "11";
    string b = "1";
    string result = sol.addBinary(a, b);
    cout << "Binary addition result: " << result << endl;

    return 0;
}