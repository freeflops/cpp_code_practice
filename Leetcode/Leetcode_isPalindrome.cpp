#include<iostream>
#include<string>
#include<algorithm>
#include<cctype>



class Solution {
public:
    bool isPalindrome(std::string s) {
        s.erase(std::remove_if(s.begin(),s.end(),std::isspace),s.end());//清除所有空格 
        s.erase(std::remove_if(s.begin(),s.end(),!::isalnum),s.end());
}
};