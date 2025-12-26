#include<iostream>
#include<string>
#include<vector>
#include<algorithm>


class Solutoin
{
public:
    bool wordBreak(std::string s,std::vector<std::string>& wordDict)
    {
        //std::vector<int> (s.size(),0);
        int max_len = 0;
        for(int i = 0;i < wordDict.size();i++)
        {
            max_len = std::max(max_len,static_cast<int>(wordDict[i].size()));

        }
        
        std::vector<std::vector<bool>> dp(s.size(),std::vector<bool>(s.size(),false));//创建二维数组，记录s[i]到s[j]之间是否可以被字典里的单词分割
        
        for(int i = 0;i < s.size();i++)
        {
            for(int j=0;j<wordDict.size();j++)
            {
                if(i-wordDict[j].size() >= 0 && s.substr(i-wordDict[j].size(),wordDict[j].size()) == wordDict[j])//判断s[i-wordDict[j].size()]到s[i]之间是否可以被字典里的单词分割
                {
                    dp[i-wordDict[j].size()][i] = true;
                }

            }

        }
    }
};