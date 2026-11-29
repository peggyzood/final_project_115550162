#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"store.h"  //自訂標頭檔用" "

int next_batch_ID=1;
product* catalog_head = NULL;
cart carts[10]={0};
promo active_promo={0};
int revenue=0,cogs=0,giftcost=0;

int main(void){

	char command[20];
	while(scanf("%s",command)!=EOF){

		if(strcmp(command,"IMPORT")==0){
			char filename[130];
			scanf("%s",filename);
			import_stock(filename);
		}
		else if(strcmp(command,"PRICE")==0){
			char Pid[16];
			int selling_price;
			scanf("%s %d",Pid,&selling_price);
			set_price(Pid,selling_price);
		}
		else if(strcmp(command,"PROMO")==0){
			char Aid[16];
			char Bid[16];
			int least_quantity_A;
			int p_percent_price_B;
			scanf("%s %d %s %d",Aid,&least_quantity_A,Bid,&p_percent_price_B);
			set_promo(Aid,least_quantity_A,Bid,p_percent_price_B);
		}
		else if(strcmp(command,"CART")==0){
			char Cid[16];
			scanf("%s",Cid);
			create_cart(Cid);    
		}
		else if(strcmp(command,"ADD")==0){
			char Cid[16];
			char Pid[16];
			int quantity;
			scanf("%s %s %d",Cid,Pid,&quantity);
			add_to_cart(Cid,Pid,quantity);  
		}
		else if(strcmp(command,"CHECKOUT")==0){
			char Cid[16];
			scanf("%s",Cid);
			checkout_cart(Cid);
		}
		else if(strcmp(command,"QUERY")==0){
			char Pid[16];
			scanf("%s",Pid);
			query_product(Pid);
		}
		else if(strcmp(command,"REPORT")==0){
			print_report();
		}
		else if(strcmp(command,"SAVE")==0){
			char filename[130];
			scanf("%s",filename);
			save_data(filename);
		}
		else if(strcmp(command,"LOAD")==0){
			char filename[130];
			scanf("%s",filename);
			load_data(filename);
		}
		else if(strcmp(command,"QUIT")==0){
			free_all_memory();       
			printf("BYE\n");
			break;
		}
	}

	return 0;
}

