#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void set_promo(const char* Aid,int least_quantity_A,const char* Bid,int p_percent_price_B){

	active_promo.is_active=1;
	strcpy(active_promo.prod_A,Aid);
	active_promo.min_qty_A=least_quantity_A;
	strcpy(active_promo.prod_B,Bid);
	active_promo.percent_B=p_percent_price_B;

	printf("OK PROMO\n");
}