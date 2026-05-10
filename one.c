#include<stdio.h>

struct Item
{
int weight;
int profit;
float ratio;
};

void sort(struct Item items[],int n)
{
for(int i=0;i<n-1;i++)
{
for(int j=0;j<n-i-1;j++)
{
if(items[j].ratio<items[j+1].ratio)
{
struct Item temp=items[j];
items[j]=items[j+1];
items[j+1]=temp;
}
}
}
}

float bound(int profit,int weight,int n,int capacity,int level,struct Item items[])
{
if(weight>=capacity)
return 0;

float result=profit;
int totalWeight=weight;

for(int i=level;i<n;i++)
{
if(totalWeight+items[i].weight<=capacity)
{
totalWeight=totalWeight+items[i].weight;
result=result+items[i].profit;
}
else
{
result=result+(capacity-totalWeight)*items[i].ratio;
break;
}
}

return result;
}

void knapsack(int n,int capacity,struct Item items[])
{
int maxProfit=0;

int queueProfit[100];
int queueWeight[100];
int queueLevel[100];

int front=0,rear=0;

queueProfit[rear]=0;
queueWeight[rear]=0;
queueLevel[rear]=-1;
rear++;

while(front<rear)
{
int profit=queueProfit[front];
int weight=queueWeight[front];
int level=queueLevel[front];
front++;

if(level==n-1)
continue;

int nextLevel=level+1;

int newWeight=weight+items[nextLevel].weight;
int newProfit=profit+items[nextLevel].profit;

if(newWeight<=capacity && newProfit>maxProfit)
{
maxProfit=newProfit;
}

if(bound(newProfit,newWeight,n,capacity,nextLevel+1,items)>maxProfit)
{
queueProfit[rear]=newProfit;
queueWeight[rear]=newWeight;
queueLevel[rear]=nextLevel;
rear++;
}

if(bound(profit,weight,n,capacity,nextLevel+1,items)>maxProfit)
{
queueProfit[rear]=profit;
queueWeight[rear]=weight;
queueLevel[rear]=nextLevel;
rear++;
}
}

printf("Maximum Profit: %d\n",maxProfit);
}

int main()
{
int n;
int capacity;

printf("Enter number of items: ");
scanf("%d",&n);

struct Item items[n];

for(int i=0;i<n;i++)
{
printf("Enter weight and profit: ");
scanf("%d%d",&items[i].weight,&items[i].profit);
items[i].ratio=(float)items[i].profit/items[i].weight;
}

printf("Enter knapsack capacity: ");
scanf("%d",&capacity);

sort(items,n);

knapsack(n,capacity,items);

return 0;
}
