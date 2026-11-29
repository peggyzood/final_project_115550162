#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void load_data(const char *filename){
	FILE *file_load = fopen(filename, "r");
    if (file_load == NULL) {
        printf("ERR FILE_OPEN\n");
        return ; 
    }

    free_all_memory();
    active_promo.is_active=0;
    revenue=0;
    cogs=0;
    giftcost=0;

    char label[32];
    int count = 0;

    // 讀NEXT_BATCH
    fscanf(file_load, "%s %d", label, &next_batch_ID);

    //讀取 PRODUCTS 與各商品資料
    fscanf(file_load, "%s %d", label, &count);
    product *p_tail = NULL;

    for (int i = 0; i < count; i++) {
        product *new_p = malloc(sizeof(product));
        fscanf(file_load, "%s %d", new_p->ID, &new_p->price);
        fscanf(file_load, " %31[^\r\n]", new_p->name); // 完整讀取含空白的商品名稱
        new_p->batch_head = NULL;
        new_p->batch_tail = NULL;
        new_p->next = NULL;

        if (catalog_head == NULL) {
            catalog_head = new_p;
        } else {
            p_tail->next = new_p;
        }
        p_tail = new_p;
    }

    //讀 PROMO
    int promo_flag = 0;
    fscanf(file_load, "%s %d", label, &promo_flag);
    if (promo_flag == 1) {
        active_promo.is_active = 1;
        fscanf(file_load, "%s %d %s %d",
               active_promo.prod_A,
               &active_promo.min_qty_A,
               active_promo.prod_B,
               &active_promo.percent_B);
    }

    //讀TOTALS
    fscanf(file_load, "%s %d %d %d", label, &revenue, &cogs, &giftcost);

    //讀BATCHES 並依序接回對應商品的 batch_tail
    fscanf(file_load, "%s %d", label, &count);
    for (int i = 0; i < count; i++) {
        char pid[16];
        batch *new_b = malloc(sizeof(batch));
        fscanf(file_load, "%s %d %d %d", pid, &new_b->ID, &new_b->quantity, &new_b->unit_cost);
        new_b->next = NULL;

        // 找到對應的商品節點
        product *target = catalog_head;
        while (target != NULL && strcmp(target->ID, pid) != 0) {
            target = target->next;
        }

        if (target != NULL) {
            if (target->batch_tail == NULL) {
                target->batch_head = new_b;
            } else {
                target->batch_tail->next = new_b;
            }
            target->batch_tail = new_b;
        } else {
            free(new_b);
        }
    }

    fclose(file_load);
    printf("OK LOAD\n"); 
}
