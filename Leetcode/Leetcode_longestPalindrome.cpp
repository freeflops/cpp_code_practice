#include<iostream>
#include<string>
#include<vector>
#include<algorithm>



class Solution {
public:
    std::string longestPalindrome(std::string s)
    {
    
    int n=s.size();

    if(n<2)
    {
        return s;//长度小于2，不是空串就是单字符串，直接返回
    }

    std::vector<std::vector<bool>>dp(n,std::vector<bool>(n,false));//二维数组dp[i][j]表示s[i]到s[j]是否是回文字符串
    for(int i=0;i<n;i++)
    {
        dp[i][i]=true;//初始化，单个字符一定是回文
    }

    int max_len=1;//最长子串长度
    int start=0;
    for(int len=2;len<=n;len++)//从2开始，枚举所有子字符串的长度，把每个子字符串都检测一遍
    {
        for(int i=0;i<=n-len;i++)
        {
            int j=len+i-1;//当前子字符串的结束位置
            {
                if(s[i]==s[j])
                {
                    if(len==2||dp[i+1][j-1])//如果去除当前头尾的子字符串是回文字符串，则该字符串也是回文字符串
                    {
                        dp[i][j]=true;//当前子字符串是回文
                        if(len>max_len)
                        {
                            max_len=len;//更新最长子串长度
                            start=i;//更新最长子串的起始位置

                        }
                    }
                }

            }
        }
    }
    return s.substr(start,max_len);//返回最长子串
    }
};

int main()
{
    std::string s="babad";
    Solution sol;
    std::string res=sol.longestPalindrome(s);
    std::cout<<res<<std::endl;
    return 0;
}