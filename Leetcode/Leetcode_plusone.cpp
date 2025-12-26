#include<iostream>
#include<vector>
using namespace std;




class Solution 
{
public:
    vector<int> plusOne(vector<int>& digits) 
    {
        digits.back()+=1;//最低位加一
        for(int i=digits.size()-1;i>0;i--)
        {

            if(digits[i]==10)
            {
                digits[i]=0;
                digits[i-1]+=1;//向前一位进位
            }   

        }
        if(digits[0]==10)
        {
            digits[0]=0;
            digits.insert(digits.begin(),1);//最高位进位，插入新元素1
        }
        return digits;//返回结果
    }
};


int main()
{
    Solution sol;
    vector<int> digits = {1,2,3};
    vector<int> result = sol.plusOne(digits);
    cout << "Result after plus one: ";
    for (int num : result) {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}