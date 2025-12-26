#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;




class Solution 
{
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) 
    {
        for(int i=0;i<=n-1;i++)
        {
            for(auto it=nums1.begin();it!=nums1.end();it++)
            {
                if(*it==0)
                {
                    *it=nums2[i];
                    break;
                }else if(*it==nums2[i])
                {
                    nums1.insert(it+1,nums2[i]);
                    if(nums1.back()==0)
                    {
                        nums1.pop_back();
                    }
                    break;
                }
            }
        }
        sort(nums1.begin(),nums1.end());
        
        
    }
};




int main()
{
    return 0;
}