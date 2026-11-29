#ifndef STORE_H   //標頭檔保護
#define STORE_H


//內層串列: batch節點
typedef struct batch{

	int ID;    //系統全域批次編號
	int quantity;   //該批次剩餘數量
	int unit_cost;  //該批次的單位成本
	struct batch* next;  // 指向同一個商品的「下一批」進貨

}batch;    //別名
extern int next_batch_ID;

//外層串列:product節點
typedef struct product{

	char name[32];
	char ID[16];
	int price;

	batch* batch_head;    //指向該商品最舊的一批貨
	batch* batch_tail;    //指向該商品最新的一批貨(進貨時用)

	struct product* next; //指向系統中下一個商品

}product;

extern product* catalog_head;

typedef struct item{
	char ID[16];
	int quantity;
	struct item* next;    //指向下個商品

}item;

typedef struct cart{
	char ID[16];
	int is_open;   //空位or使用中
	item* first_item;

}cart;

extern cart carts[10];

typedef struct promo {
    int is_active;      // 0 = 目前無促銷, 1 = 有促銷規則
    char prod_A[16];    // 指定購買商品 A 的 ID
    int min_qty_A;      // A 需要買滿的數量 N
    char prod_B[16];    // 享有折扣商品 B 的 ID
    int percent_B;      // B 的折扣百分比 P
} promo;

extern promo active_promo;

extern int revenue,cogs,giftcost;


// 庫存與商品管理
int import_stock(const char *filename);
void set_price(const char *Pid, int price);
void query_product(const char *Pid);

// 促銷設定
void set_promo(const char *Aid, int least_quantity_A, const char *Bid, int p_percent_price_B);

// 購物車與結帳
void create_cart(const char *Cid);
void add_to_cart(const char *Cid, const char *Pid, int quantity);
void close_cart(cart *c);
void checkout_cart(const char *Cid);

// 報表、存讀檔與記憶體釋放
void print_report(void);
void save_data(const char *filename);
void load_data(const char *filename);
void free_all_memory(void);


#endif