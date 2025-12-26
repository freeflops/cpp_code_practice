#include <string>
#include<iostream>
using namespace std;



class Solution {
public:
    int strStr(string haystack, string needle) {
        int pos=haystack.find(needle);
        if(needle.empty()||haystack.empty()||pos==string::npos)
        {
            return -1;
        }else
        {
            return haystack.find(needle);
        }
    }
};

int main()
{
    Solution sol;
    string haystack = "hello";
    string needle = "ll";
    int index = sol.strStr(haystack, needle);
    cout << "Index of first match: " << index << endl;

    return 0;
}