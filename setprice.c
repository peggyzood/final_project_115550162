#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void set_price(const char *Pid,int price){

	if(catalog_head==NULL){                //沒商品
		printf("ERR NO_PRODUCT\n");
		return;
	}

	product* findp=catalog_head;

	while(strcmp(findp->ID,Pid)!=0){
		if(findp->next!=NULL){
			findp=findp->next;
		}
		else{                             //沒商品
			printf("ERR NO_PRODUCT\n");
			return;
		}
	}
	findp->price=price;
	printf("OK PRICE %s %d\n",Pid,price);
    
    return;

}