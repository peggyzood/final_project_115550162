#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void create_cart(const char* Cid){

	int empty_idx = -1;

	for(int i=0;i<10;++i){      //找空位開啟購物車
		if(carts[i].is_open==0){
			empty_idx=i;
		}
	}
	carts[empty_idx].is_open=1;
	strcpy(carts[empty_idx].ID,Cid);
	carts[empty_idx].first_item = NULL;

	printf("OK CART %s\n",Cid);
}





