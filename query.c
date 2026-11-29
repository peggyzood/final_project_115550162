#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void query_product(const char* Pid){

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

	//先計算總存貨量再走訪每個批次

	int stock=0;                      //計算存貨量 (一批一批算)
	batch* b=findp->batch_head;
	while(b!=NULL){
		stock+=b->quantity;
		b=b->next;
	}
	
	if(findp->price==-1){              //尚未定價
		printf("QUERY %s %s price=none stock=%d\n",Pid,findp->name,stock);
	}
	else{
		printf("QUERY %s %s price=%d stock=%d\n",Pid,findp->name,findp->price,stock);
	}
	if(stock==0){        //沒有存貨
		return;
	}
	b=findp->batch_head;              //每批貨的資料 (一批一批印)
	while(b!=NULL){
		printf("  #%d qty=%d cost=%d\n",b->ID,b->quantity,b->unit_cost);
		b=b->next;
	}
	
    
    return;

}