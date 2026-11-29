#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

void close_cart(cart* c){
	item* ifree=c->first_item;
	while(ifree!=NULL){
		item* nexti=ifree->next;
		free(ifree);
		ifree=nexti;
	}
	c->first_item=NULL;
	c->ID[0]='\0';
	c->is_open=0;
}

void checkout_cart(const char* Cid){

	int current_cart=-1;                //找要結帳的車
	for(int i=0;i<10;++i){
		if(strcmp(carts[i].ID,Cid)==0){
			current_cart=i;
			break;
		}
	}
	if(current_cart==-1){
		printf("ERR NO_CART\n");
		return;
	}

	product* findp=catalog_head;
	item* check_item=carts[current_cart].first_item;
	int promo_trigger=0;

	//先檢查這台可不可以合法結帳 和有沒有達到促銷門檻
	while(check_item!=NULL){

		while(strcmp(findp->ID,check_item->ID)!=0){   //找商品
			findp=findp->next;
		}
		if(findp->price==-1){              //先檢查有沒有價格
			printf("ERR NO_PRICE\n");
			close_cart(&carts[current_cart]);
			return;
		}

		int stock=0;                      //計算存貨量 夠不夠
		batch* b=findp->batch_head;
		while(b!=NULL){
			stock+=b->quantity;
			b=b->next;
		}
		
		if(stock<check_item->quantity){              
			printf("ERR INSUFFICIENT %s\n",findp->ID);
			close_cart(&carts[current_cart]);
			return;
		}

		if(active_promo.is_active==1 && strcmp(active_promo.prod_A,check_item->ID)==0 && check_item->quantity>=active_promo.min_qty_A){
			promo_trigger=1;
		}

		check_item=check_item->next;
	}
	

	//開始結帳
	printf("RECEIPT %s\n",carts[current_cart].ID);
	check_item=carts[current_cart].first_item;
	findp=catalog_head;
	int total=0,cost=0,percent;

	while(check_item!=NULL){

		while(strcmp(findp->ID,check_item->ID)!=0){   //找商品
			findp=findp->next;
		}
		//是否為打折商品
		if(promo_trigger==1 && strcmp(active_promo.prod_B,check_item->ID)==0) percent=active_promo.percent_B;
		else percent=100;

		int subtotal=(findp->price*check_item->quantity*percent+50) / 100;
		total+=subtotal;

		//開始扣庫存
		int qty=check_item->quantity;
		while(qty!=0){
			batch* b=findp->batch_head;
			if(b->quantity>qty){       //最舊批是夠的
				b->quantity-=qty;
				cost+=qty*b->unit_cost;
				qty=0;
			}
			else{                        //最舊批不夠
				cost+=b->quantity*b->unit_cost;
				qty-=b->quantity;

				findp->batch_head=b->next;                            //把賣完的批次節點free掉
				if(findp->batch_head==NULL) findp->batch_tail=NULL;  //完全沒貨了
				free(b);

			}
		}
		if(percent==100) printf("  %s x%d @%d = %d\n",findp->ID,check_item->quantity,findp->price,subtotal);
		else printf("  %s x%d @%d *%d%% = %d\n",findp->ID,check_item->quantity,findp->price,percent,subtotal);
		check_item=check_item->next;
	}
	printf("TOTAL %d\n",total);
	printf("COST %d\n",cost);

	//送禮
	int spend=total;
	int give_gift=0;  //紀錄是否送過禮
	int gcost=0;   //禮物成本
	int gsubcost=0;

	if(spend<1000){
		printf("GIFT none\n");
	}
	while(spend/1000>0){
		product* pgift=catalog_head;
		while(pgift!=NULL && (pgift->price==-1 || pgift->batch_head==NULL) ){   //找第一個有價格和庫存的商品
			pgift=pgift->next;
		}
		if(pgift==NULL && give_gift==0){
			printf("GIFT none\n");
			break;
		}
		else if(pgift==NULL && give_gift==1){
			printf("GIFT_SHORT %d\n",spend/1000);
			break;
		}
		int min_diff=pgift->price-pgift->batch_head->unit_cost;
		product* pcheck=pgift->next;                                       //開始依序比較價格-最舊批次的成本
		while (pcheck != NULL) {
            if (pcheck->price != -1 && pcheck->batch_head != NULL) {
                int diff = pcheck->price - pcheck->batch_head->unit_cost;
                if (diff < min_diff) {
                    min_diff = diff;
                    pgift = pcheck;
                }
            }
            pcheck = pcheck->next;
        }

		pgift->batch_head->quantity-=1;  //送出禮物
		gsubcost=pgift->batch_head->unit_cost;
		gcost+=gsubcost;
		give_gift=1;

		if(pgift->batch_head->quantity==0){
			batch* old=pgift->batch_head;
			pgift->batch_head=pgift->batch_head->next;
			if(pgift->batch_head==NULL) pgift->batch_tail=NULL;  
			free(old);
		}

		printf("GIFT %s @%d\n",pgift->ID,gsubcost);
		spend-=1000;
	}

	printf("PROFIT %d\n",total-cost-gcost);

	revenue+=total;cogs+=cost,giftcost+=gcost;

	close_cart(&carts[current_cart]);

}