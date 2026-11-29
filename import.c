#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

int import_stock(const char *filename){

	// 1. 開啟檔案並加上防呆檢查
    FILE *file_stock = fopen(filename, "r");
    if (file_stock == NULL) {
        printf("ERR FILE_OPEN\n");
        return 0; // 匯入失敗，不改變狀態
    }


	char b[130];
	int imported_count=0;  // 用來計算成功匯入的批次數量

	while(fgets(b,sizeof(b),file_stock)!=NULL){

		b[strcspn(b,"\r\n")]='\0';//移除換行符號 *******

		char* pos_hash =strstr(b,"###");
		char* pos_at =strstr(b,"@@@");
		char* pos_and =strstr(b,"&&&");

		if (!pos_hash || !pos_at || !pos_and) continue; // 預防空行或錯誤格式***********

		batch* new_batch=malloc(sizeof(batch));  //分配記憶體給新的批次
		new_batch->ID=next_batch_ID++;         //紀錄新批次ID 
		new_batch->quantity=atoi(pos_at+3);           //紀錄新批次數量
		new_batch->unit_cost=atoi(pos_and+3);          //紀錄新批次單位成本
		new_batch->next=NULL;
		//**********
		char id[16]={0};   //初始化為\0,\0,\0
		char name[32]={0};
		strncpy(id,b,pos_hash-b);      //strncpy 不會自動在字串最後補上結尾符號 \0
		strncpy(name,pos_hash+3,pos_at-(pos_hash+3));

		product *pcheck = catalog_head;
    	product *pcurrent = NULL;
    	product *prev = NULL;
	
		while (pcheck != NULL && strcmp(pcheck->ID,id)<0) { //目前節點ID較小就繼續找
        	prev = pcheck;
        	pcheck = pcheck->next;
    	}

    	if (pcheck != NULL && strcmp(pcheck->ID, id) == 0) {  //停下時先檢查是否找到了
            pcurrent = pcheck;
        }

    	// 沒找到，建立新商品並串在整個系統的尾端 (或開頭)或prev和check之間
    	if (pcurrent == NULL) {
        	pcurrent = malloc(sizeof(product));
        	strcpy(pcurrent->ID, id);
        	strcpy(pcurrent->name, name);
        	pcurrent->price = -1; // 尚未定價
        	pcurrent->batch_head = NULL;
        	pcurrent->batch_tail = NULL;

        	pcurrent->next = pcheck;

        	if (prev == NULL) {
            	catalog_head = pcurrent; // 這是全系統第一個商品
        	} 
        	else{
        		prev->next = pcurrent;   // 接在最後一個商品後面或插在中間
        	}
    	}
		//********
		//將庫存batch放入pcurrent
		if(pcurrent->batch_tail==NULL){         
			pcurrent->batch_head=new_batch;
		}
		else{
			pcurrent->batch_tail->next=new_batch;
		}
		pcurrent->batch_tail=new_batch;
		imported_count++;

	}
	// 關閉檔案並印出規定格式的成功訊息
    fclose(file_stock);
    printf("OK IMPORT %d\n", imported_count);
    
    return imported_count;

}