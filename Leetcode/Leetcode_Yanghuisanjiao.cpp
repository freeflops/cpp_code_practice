#include<iostream>
#include<vector>
using namespace std;

class Solution {
public:
    vector<vector<int> > generate(int numRows) {
        vector<vector<int> > res;
        
       for(int i = 0; i < numRows; i++)
       {
        res.push_back(vector<int>(i+1, 0));res[i][0]=1;
        res[i][i]=1;//边界条件
        for(int j=1;j<i;j++)
        {
            res[i][j]=res[i-1][j-1]+res[i-1][j];
        }
       }
       return res;
    }
};

int main()
{
    Solution s;
    vector<vector<int> > res=s.generate(5);
    for(int i=0;i<res.size();i++)
    {
        for(int j=0;j<res[i].size();j++)
        {
            cout<<res[i][j]<<" ";
        }
        cout<<endl;
    }
    return 0;
}


