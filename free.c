#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void free_all_memory(void){

	product* pfree=catalog_head;

	while(pfree!=NULL){
		product* nextp=pfree->next;  //先備份下一個商品的位址

		//釋放此商品所有批次
		batch* bfree=pfree->batch_head;
		while(bfree!=NULL){
			batch* nextb=bfree->next;
			free(bfree);
			bfree=nextb;
		}
		free(pfree);
		pfree=nextp;
	}

	catalog_head=NULL; //頭指標歸零避免懸空


	//關購物車
    for (int i = 0; i < 10; i++) {
    	if (carts[i].is_open == 1) {
        	close_cart(&carts[i]);
    	}
	}

    return;

}