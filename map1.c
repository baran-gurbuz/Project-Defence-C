#include "raylib.h"

#define ROW 9
#define COLUMN 16

void randommap(int arr[ROW][COLUMN], Vector2 path[], int *pathCount)	{

	
	arr[4][0]=1;
	arr[4][1]=1;
	arr[4][2]=1;
	arr[3][1]=2;
	arr[5][1]=2;
	
	path[1].x = 40;	//düşman yolu başlangıcı belirleme
	path[1].y = 360;
	path[2].x = 120;
	path[2].y = 360;
	path[3].x = 200;
	path[3].y = 360;
	
	int x=2,y=4,xcount=0;
	int i,k;

	for(i=0; i<ROW; i++)	//sınırların belirlenmesi
	{
		if(i==4)
		{
			continue;
		}
		arr[i][0]=3;
	}
	for(i=0; i<COLUMN; i++)	//sınırların belirlenmesi
	{
		arr[0][i]=3;
		arr[ROW-1][i]=3;
	}
	
	i=4;
	
	while(xcount<COLUMN)
	{//üst alt ve sağ karenin kontrolü yapılıp uygun olanlardan rasgele biri seçiliyor
		if(arr[y-1][x]==0)
		{
			if(arr[y][x+1]==0)
			{
				if(arr[y+1][x]==0)
				{
					k=GetRandomValue(1,3);
				}
				else
				{
					k=GetRandomValue(1,2);
				}
			}
			else
			{
				if(arr[y+1][x]==0)
				{
					if(GetRandomValue(1,2)==1)
					k=1;
					else
					k=3;
				}
				else
				{
					k=1;
				}
			}
		}
		else
		{
			if(arr[y][x+1]==0)
			{
				if(arr[y+1][x]==0)
				{
					k=GetRandomValue(2,3);
				}
				else
				{
					k=2;
				}
			}
		}
		//burada önce gidilmeyen kareler bloklanıyor, sonra sonraki kareye ilerleniyor
		if(k==1)
		{
			if(arr[y][x-1]!=1)		arr[y][x-1]=2;
			if(arr[y+1][x-1]!=1)	arr[y+1][x-1]=2;
			if(arr[y+1][x]!=1)		arr[y+1][x]=2;
			if(arr[y+1][x+1]!=1)	arr[y+1][x+1]=2;			
			if(arr[y][x+1]!=1)		arr[y][x+1]=2;									
			
			y--;
			arr[y][x]=1;
			
			path[i].x = x * 80 + 40;	//dümna karakterler nereden geçecek belirleniyor
			path[i].y = y * 80 + 40;
			i++;
		}
		else if(k==2)
		{
			if(arr[y-1][x]!=1)		arr[y-1][x]=2;			
			if(arr[y-1][x-1]!=1)	arr[y-1][x-1]=2;
			if(arr[y][x-1]!=1)		arr[y][x-1]=2;
			if(arr[y+1][x-1]!=1)	arr[y+1][x-1]=2;
			if(arr[y+1][x]!=1)		arr[y+1][x]=2;
												
			x++;
			arr[y][x]=1;
			xcount++;
		
			path[i].x = x * 80 + 40;		//düşman karakterlerin nereden hareket edeceğini planlıyorum
			path[i].y = y * 80 + 40;
			i++;
		}
		else
		{
			if(arr[y][x-1]!=1)		arr[y][x-1]=2;
			if(arr[y-1][x-1]!=1)	arr[y-1][x-1]=2;
			if(arr[y-1][x]!=1)		arr[y-1][x]=2;
			if(arr[y-1][x+1]!=1)	arr[y-1][x+1]=2;
			if(arr[y][x+1]!=1)		arr[y][x+1]=2;
																		
			y++;
			arr[y][x]=1;
			
			path[i].x = x * 80 + 40;		//düşman karakterlerin nereden hareket edeceğini planlıyor
			path[i].y = y * 80 + 40;
			i++;
		}
		if(x==15)
		break;
	}
	
	*pathCount = i;
}	
