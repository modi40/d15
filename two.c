#include<stdio.h>

int graph[10][10];
int color[10];
int n,m;

int isSafe(int vertex,int c)
{
for(int i=0;i<n;i++)
{
if(graph[vertex][i]==1 && color[i]==c)
{
return 0;
}
}

return 1;
}

int graphColoring(int vertex)
{
if(vertex==n)
{
return 1;
}

for(int c=1;c<=m;c++)
{
if(isSafe(vertex,c))
{
color[vertex]=c;

if(graphColoring(vertex+1))
{
return 1;
}

color[vertex]=0;
}
}

return 0;
}

int main()
{
printf("Enter number of vertices: ");
scanf("%d",&n);

printf("Enter adjacency matrix:\n");

for(int i=0;i<n;i++)
{
for(int j=0;j<n;j++)
{
scanf("%d",&graph[i][j]);
}
}

printf("Enter number of colors: ");
scanf("%d",&m);

for(int i=0;i<n;i++)
{
color[i]=0;
}

if(graphColoring(0))
{
printf("Solution Exists:\n");

for(int i=0;i<n;i++)
{
printf("Vertex %d ---> Color %d\n",i,color[i]);
}
}
else
{
printf("No Solution Exists\n");
}

return 0;
}
