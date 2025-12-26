#include<iostream>
#include<string>
#include<unordered_map>
using namespace std;
//罗马数字中，如果右边数字大于左边数字（ⅠⅤ），两个数字表达一个数（Ⅳ），值等于右边数字减去左边数字（Ⅳ=Ⅴ-Ⅰ）
//关键在于检测两个符号的大小觉得相加还是相减
//这个方法的核心思想是：遇到小数在大数左边的情况，就按“减法”处理；否则按“加法”处理。 
     

 
class Solution {
public:
    int romanToInt(string s) {
        unordered_map<char,int>RomanMap=
        {
           {'I',1},
           {'V',5},
           {'X',10},
           {'L',50},
           {'C',100},
           {'D',500},
           {'M',1000}
        };
        
        int result=0;//累加结果，是最后的返回值
        int n=s.length();//便利次数，最理想情况下便利所有字符均为加法，则便利s.lenth()次

        for(int i=0;i<n;i++)
        {

            int current=RomanMap[s[i]];
            if(i<n-1&&current<RomanMap[s[i+1]])//到最后一位字符时往后判断没有意义，所以最多检测到n-1次
            {
                result+=RomanMap[s[i+1]]-current;
                ++i;//这种情况下两个字符串合并为一个字符串处理了，所以跳过下一个字符直接处理下下个
            }
            else
            {
                result+=current;//当前条件判断是加法，直接相加
            }

        }
        return result;

    }
};


int main()
{
    Solution sol;//创建方法对象
     std::string input = "MCMXCIV";//这是一个测试用例

    int output=sol.romanToInt(input);//期望输出是1994

    cout<<output;
  
  return 0;

}