#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void save_data(const char *filename){

	FILE *file_save = fopen(filename, "w");
    if (file_save == NULL) {
        printf("ERR FILE_OPEN\n");
        return ; // 存檔失敗，不改變狀態
    }

    fprintf(file_save,"NEXT_BATCH %d\n",next_batch_ID);  

    int number_of_product=0;    //數商品
    product* p=catalog_head;
    while(p!=NULL){
    	number_of_product++;
    	p=p->next;
    }
    fprintf(file_save,"PRODUCTS %d\n",number_of_product);
    p=catalog_head;
    while(p!=NULL){                                    //存商品資訊
    	fprintf(file_save,"%s %d\n",p->ID,p->price);
    	fprintf(file_save,"%s\n",p->name);
    	p=p->next;
    }

    if(active_promo.is_active==0){
    	fprintf(file_save,"PROMO 0\n");
    }
    else{
    	fprintf(file_save,"PROMO 1\n");
    	fprintf(file_save,"%s %d %s %d\n",active_promo.prod_A,active_promo.min_qty_A,active_promo.prod_B,active_promo.percent_B);
    }

    fprintf(file_save,"TOTALS %d %d %d\n",revenue,cogs,giftcost);

    int remain_batch=0;
    p=catalog_head;
    while(p!=NULL){                   //數批次
    	batch* b=p->batch_head;
    	while(b!=NULL){
    		remain_batch++;
    		b=b->next;
    	}
    	p=p->next;
    }
    fprintf(file_save,"BATCHES %d\n",remain_batch);       
    p=catalog_head;                                        //存批次資訊
    while(p!=NULL){
    	batch* b=p->batch_head;
    	while(b!=NULL){
    		fprintf(file_save,"%s %d %d %d\n",p->ID,b->ID,b->quantity,b->unit_cost);
    		b=b->next;
    	}
    	p=p->next;
    }
    printf("OK SAVE\n");
    fclose(file_save);
}



