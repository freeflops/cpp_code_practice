#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
using namespace std;


class Solution 
{
public:
    string longestCommonPrefix(vector<string>& strs) 
    {  string result="";
        if(strs.empty())//检查容器是否为空
        {

            return "";//返回空串

        }else
        {

            string minlen=strs[0];  
          
            for(const string &s:strs)
            {
              if(s.length()<minlen.length())
              {

                minlen=s;//找到最小串

              }
            }   
            for(int i=0;i<minlen.length();i++)//用最小串来逐个遍历
            {
                    char current=minlen[i];
                for(int j=0;j<strs.size();j++)
                {
                    if(strs[j][i]!=current)
                    {
                        return result;
                    }
                }
                result+=current;//添加到结果中
            }
                    
        }

        return result;

    }
};


int main()
{
    Solution sol;
    vector<string>strs ={"flower","flow","flight"};
    std::string output=sol.longestCommonPrefix(strs);
    cout<<output<<endl;
  
    return 0;
}