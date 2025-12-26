#include<iostream>
#include<string>
using namespace std;


class Solution {
public:
    int lengthOfLastWord(string s) {
        string newstr;
        int n=s.length();
        for(int i=n-1;i>=0;i--)
        {
            if(s[i]!=' ')
            {
                newstr+=s[i];//从后向前找到最后一个单词并存储到新字符串中
            }else
            {
                if(!newstr.empty())//如果已经开始记录最后一个单词，遇到空格则停止
                {
                    break;
                }
            }

        }

        return newstr.length();//返回最后一个单词的长度
    }
};

int main()
{
    Solution sol;
    string s = "Hello World";
    int length = sol.lengthOfLastWord(s);
    cout << "Length of last word: " << length << endl;

    return 0;
}