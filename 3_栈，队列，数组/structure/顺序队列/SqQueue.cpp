// 顺序队列（rear指针指向队尾元素）
#include <iostream>
using namespace std;

#define MaxSize 20

typedef struct SqQueue
{
    int data[MaxSize];
    int front;
    int rear;
    int tag; // tag=0表示上一操作为删除，tag=1表示上一操作为插入
} SqQueue;

bool InitQueue(SqQueue &Q);
bool isEmpty(SqQueue Q);
bool isFull(SqQueue Q);
bool EnQueue(SqQueue &Q, int e);
bool DeQueue(SqQueue &Q, int &e);
bool GetHead(SqQueue Q, int &e);

int main()
{

    return 0;
}

bool InitQueue(SqQueue &Q)
{
    Q.front = 0;
    Q.rear = MaxSize - 1;
    Q.tag = 0;
    return true;
}

bool isEmpty(SqQueue Q)
{
    if ((Q.rear + 1) % MaxSize == Q.front && Q.tag == 0)
    {
        return true;
    }
    return false;
}

bool isFull(SqQueue Q)
{
    if ((Q.rear + 1) % MaxSize == Q.front && Q.tag == 1)
    {
        return true;
    }
    return false;
}

bool EnQueue(SqQueue &Q, int e)
{
    if (isFull(Q))
    {
        return false;
    }
    Q.rear = (Q.rear + 1) % MaxSize;
    Q.data[Q.rear] = e;
    Q.tag = 1;
    return true;
}

bool DeQueue(SqQueue &Q, int &e)
{
    if (isEmpty(Q))
    {
        return false;
    }
    e = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxSize;
    Q.tag = 0;
    return true;
}

bool GetHead(SqQueue Q, int &e)
{
    if (isEmpty(Q))
    {
        return false;
    }
    e = Q.data[Q.front];
    return true;
}