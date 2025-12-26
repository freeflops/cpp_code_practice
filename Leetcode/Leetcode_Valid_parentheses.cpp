#include <iostream>
#include <string>
#include <stack>

using namespace std;

class Solution {
public:
    bool isValid(string s) 
    {
        int n=s.length();
        stack<char> st;

        for(int i=0;i<n;i++)
        {
            if (s[i]=='('||s[i]=='{'||s[i]=='[')
            {
                st.push(s[i]);
            }else
            {
                if(st.empty()) return false;
                char top=st.top();
                st.pop();
                if((s[i]==')'&&top!='(')||(s[i]=='}'&&top!='{')||(s[i]==']'&&top!='['))
                    {
                        return false;
                    }
            }
            
        }
       return st.empty();
    }
        
};


int main()
{
    Solution sol;
    string s = "()[]{}";
    bool output=sol.isValid(s);
    cout<<std::boolalpha<<output<<endl;
  
    return 0;
}