#include <iostream>
#include <string>
using namespace std;

int main()
{
    string s, st;
    cin >> s;

    for (char c : s)
    {
        if (c == '(' || c == '[' || c == '{')
        {
            st.push_back(c);
        }
        else if (c == ')' || c == ']' || c == '}')
        {
            if (st.empty())
            {
                cout << "NO" << endl;
                return 0;
            }
            char top = st.back();
            if ((c == ')' && top == '(') ||
                (c == ']' && top == '[') ||
                (c == '}' && top == '{'))
            {
                st.pop_back();
            }
            else
            {
                cout << "NO" << endl;
                return 0;
            }
        }
    }

    cout << (st.empty() ? "YES" : "NO") << endl;
    return 0;
}
