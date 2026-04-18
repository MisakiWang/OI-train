namespace Hash
{
    const int N = 50000;  //定义总共存入哈希表的数字个数
    const int b = 999979; //定义哈希函数中的模数
    int tot, adj[H], nxt[N], num[N];
    int top, stk[N];

    void init() //初始化哈希表（多组数据时使用）
    {
        tot = 0;
        while (top)
            adj[stk[top--]] = 0; //我们用一个栈存储下出现过的哈希值
                                 //每次只要把出现过的哈希值的链表清0即可，用于节省时间
    }

    void insert(int key) //将一个数字插入哈希表
    {
        int h = key % b; //除余法
        for (int e = adj[h]; e; e = nxt[e])
            if (num[e] == key)
                return; //如果链表中已经出现过当前的数字就不用再存储一遍
        if (!adj[h])    //把第一次出现的哈希值入栈
            stk[++top] = h;
        nxt[++tot] = adj[h], adj[h] = tot;
        num[tot] = key; //用类似领接表的方式建立链表，存储下所有哈希值等于h的数字
    }

    bool query(int key) //查询数字x是否存在于哈希表中
    {
        int h = key % b; //同样先取余，求其哈希值
        for (int e = adj[h]; e; e = nxt[e])
            if (num[e] == key)
                return true; //查询对应的哈希值的链表，查询到则表示存在
        return false;        //不存在返回false
    }
} // namespace Hash