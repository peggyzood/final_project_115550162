#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void add_to_cart(const char* Cid,const char* Pid,int quantity){

	//檢查有沒有這台車和車是否是啟用狀態
	int current_cart=-1;
	for(int i=0;i<10;++i){
		if(carts[i].is_open==1 && strcmp(carts[i].ID,Cid)==0){
			current_cart=i;
			break;
		}
	}
	if(current_cart==-1){
		printf("ERR NO_CART\n");
		return ;
	}

	//檢查有沒有這商品
    product *pcurrent = catalog_head;
	while (pcurrent != NULL && strcmp(pcurrent->ID,Pid)<0) { //目前節點ID較小就繼續找
        pcurrent = pcurrent->next;
    }

    if (pcurrent== NULL || strcmp(pcurrent->ID,Pid)!=0) {  //沒有此商品
        printf("ERR NO_PRODUCT\n");
		return ;
    }

    //有商品 依照商品ID放入購物車
	item* currenti=carts[current_cart].first_item;
	item* previ=NULL;
	int total_quantity=quantity;

	while(currenti!=NULL && strcmp(currenti->ID,Pid)<0){
		previ=currenti;
		currenti=currenti->next;
	}
	if(currenti!=NULL && strcmp(currenti->ID,Pid)==0){
		currenti->quantity+=quantity;
		total_quantity=currenti->quantity;
	}
	else{
		item* new_item=malloc(sizeof(item));
		strcpy(new_item->ID,Pid);
		new_item->quantity=quantity;
		new_item->next=currenti;

		if(previ==NULL){  //插在開頭
			carts[current_cart].first_item=new_item;
		}
		else{ //插在尾巴或中間
			previ->next=new_item;
		}
	}
	printf("OK ADD %s %s %d\n",Cid,Pid,total_quantity);
	
}