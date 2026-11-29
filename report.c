#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void print_report(void){
	printf("REPORT\n");

	product* print_product=catalog_head;
	while(print_product!=NULL){
		int stock=0;                      //計算存貨量 (一批一批算)
		int value=0;
		batch* b=print_product->batch_head;
		while(b!=NULL){
			stock+=b->quantity;
			value+=b->quantity*b->unit_cost;
			b=b->next;
		}
		if(stock>0) printf("  %s stock=%d value=%d\n",print_product->ID,stock,value);
		print_product=print_product->next;
	}
	printf("REVENUE %d\n",revenue);
	printf("COGS %d\n",cogs);
	printf("GIFTCOST %d\n",giftcost);
	printf("PROFIT %d\n",revenue-cogs-giftcost);
}