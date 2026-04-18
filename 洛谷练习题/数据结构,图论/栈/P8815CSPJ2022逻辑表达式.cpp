#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 6;
char s[N];
int a, b, ans1, ans2;

stack<int> st;
stack<char> cs;

void hh()
{
    int b = st.top();
    st.pop();
    int a = st.top();
    st.pop();
    cs.pop();
    st.push(a | b);
}

void yy()
{
    int b = st.top();
    st.pop();
    int a = st.top();
    st.pop();
    cs.pop();
    st.push(a & b);
}

bool check(int k)
{
    if (st.top() == 1 && s[k] == '|')
        return true;
    if (st.top() == 0 && s[k] == '&')
        return true;
    return false;
}

int main()
{
    scanf("%s", s);
    int l = strlen(s);
    int i = 0;
    while (i < l)
    {
        if (s[i] == '0' || s[i] == '1')
        {
            st.push(s[i] - '0');
            i++;
            if (i >= l)
                break;
            continue;
        }
        if (s[i] == '(')
        {
            cs.push(s[i]);
            i++;
            if (i >= l)
                break;
            continue;
        }
        if (s[i] == ')')
        {
            while (!cs.empty() && cs.top() != '(')
            {
                if (cs.top() == '&')
                    yy();
                else if (cs.top() == '|')
                    hh();
            }
            cs.pop();
            i++;
            if (i >= l)
                break;
            continue;
        }
        if (s[i] == '|')
        {
            while (!cs.empty() && (cs.top() == '|' || cs.top() == '&'))
            {
                if (!cs.empty() && cs.top() == '|')
                    hh();
                else if (!cs.empty() && cs.top() == '&')
                    yy();
            }

            if (check(i))
            {
                ans1++;
                if (s[i + 2] == '&')
                {
                    i += 4;
                    if (i >= l)
                        break;
                }
                else if (s[i + 1] == '(')
                {
                    i++;
                    while (s[i] != ')')
                        i++;
                    i++;
                    if (i >= l)
                        break;
                }
                else
                    i += 2;
                if (i >= l)
                    break;
            }
            else
            {
                cs.push(s[i]);
                i++;
                if (i >= l)
                    break;
            }
            continue;
        }
        if (s[i] == '&')
        {
            if (!cs.empty() && cs.top() == '&')
                yy();
            if (check(i))
            {
                ans2++;
                if (s[i + 1] == '(')
                {
                    i++;
                    while (s[i] != ')')
                        i++;
                    i++;
                    if (i >= l)
                        break;
                }
                else
                    i += 2;
            }
            else
            {
                cs.push(s[i]);
                i++;
                if (i >= l)
                    break;
            }
            if (i >= l)
                break;
            continue;
        }
    }
    while (!cs.empty())
    {
        if (!cs.empty() && cs.top() == '|')
            hh();
        else if (!cs.empty() && cs.top() == '&')
            yy();
    }
    printf("%d\n%d %d", st.top(), ans2, ans1);
    return 0;
}