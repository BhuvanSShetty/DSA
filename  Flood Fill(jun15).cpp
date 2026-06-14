#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:

    void dfs(vector<vector<int>>& image,
             int r,
             int c,
             int color,
             int oldColor)
    {
        int n = image.size();
        int m = image[0].size();

        if(r < 0 || c < 0 ||
           r >= n || c >= m ||
           image[r][c] != oldColor)
        {
            return;
        }

        image[r][c] = color;

        dfs(image,r+1,c,color,oldColor);
        dfs(image,r-1,c,color,oldColor);
        dfs(image,r,c+1,color,oldColor);
        dfs(image,r,c-1,color,oldColor);
    }

    vector<vector<int>> floodFill(
        vector<vector<int>>& image,
        int sr,
        int sc,
        int color)
    {
        int oldColor = image[sr][sc];

        if(oldColor == color)
            return image;

        dfs(image,sr,sc,color,oldColor);

        return image;
    }
};

int main()
{
    Solution s;

    vector<vector<int>> image = {
        {1,1,1},
        {1,1,0},
        {1,0,1}
    };

    int sr = 1;
    int sc = 1;
    int color = 2;

    vector<vector<int>> ans =
        s.floodFill(image,sr,sc,color);

    cout << "Flood Fill Result:\n";

    for(int i=0;i<ans.size();i++)
    {
        for(int j=0;j<ans[0].size();j++)
        {
            cout << ans[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}