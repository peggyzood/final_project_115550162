# Final Project Report: Store Inventory and Multi-Batch Pricing System

<!--
HOW TO USE THIS TEMPLATE (delete this comment block before you submit)

1. Keep every section number and heading as written, in English and in this order.
   Do not remove, merge or reorder sections.
2. You may write the content in Chinese or in English.
3. Delete all "> Guide:" blocks and replace every <placeholder> before you submit.
4. Explain in your own words, and name the file and function for each point,
   e.g. "store.c: take_fifo()". Short and specific is better than long.
5. Export the report as report.pdf and put it in the root of your repo.
-->

## 0. Basic Information

| Item | Content |
| --- | --- |
| Name | 林姵岑 |
| Student ID | 115550162 |
| GitHub repo URL | https://github.com/peggyzood/final_project_115550162.git |
| Development environment | Windows 11 (WSL Ubuntu), Sublime Text, gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0  |
| Did you use AI? | Yes |

## 1. Program Structure

> Guide: One row per `.c` and `.h` file: its job and its main functions. Then explain
> in a few sentences how `main` handles one command, from reading the line to calling
> the function in another file.

| File | Job | Main functions / contents |
| --- | --- | --- |
| `main.c` | 讀取輸入和呼叫函式 | 'main()' |
| `import.c` |讀取批貨建立商品和庫存清單 | 'import_stock()' |
| `setprice.C` | 登錄商品價格 | 'set_price()' |
| `promo.c` |記錄現有促銷資訊 | 'set_promo()' |
| `cart.c` | 開啟一台購物車 | 'create_cart.c' |
| `add.c` | 把商品加入購物車 | 'add_to_cart()' |
| `checkout.c` | 結帳送禮,關購物車 | 'checkout_cart()','close_cart()'|
| `query.c` | 印出商品資訊 | 'query_product()' |
| `report.c` | 印出剩餘庫存和收支結報 | 'print_report()' |
| `save.c` | 存檔 | 'save_data()' |
| `load.c` | 載入新資料 | 'load_data()' |
| `free.c` | 清空資訊釋放記憶體 | 'free_all_memory()' |
| `store.h` | 定義structure,宣告跨檔案變數跟function prototype | 'typedef struct batch','typedef struct product','typedef struct item','typedef struct cart','typedef struct promo','extern int next_batch_ID','extern product* catalog_head','extern cart carts[10]','extern promo active_promo','extern int revenue,cogs,giftcost',各個.c的prototype |

例如:scanf(%s讀字串)讀取到'import'的時候，再scanf(%s讀字串)讀檔案名稱，main接著會呼叫import_stock()，並把要讀的檔名傳給它。

## 2. Data Structures

> Guide: Show your structs and explain the fields that are not obvious. Draw how the
> products, batches and carts link together (a hand drawing or any tool is fine).
> Then answer briefly:
> - How do you keep the batches of a product in FIFO order?
> - When is a batch freed, and how do you free all memory at QUIT?

```c
typedef struct batch {
    int ID;
    int quantity;
    int unit_cost;
    struct batch* next;
} batch;

typedef struct product {
    char name[32];
    char ID[16];
    int price;
    batch* batch_head;
    batch* batch_tail;
    struct product* next;
} product;

typedef struct item {
    char ID[16];
    int quantity;
    struct item* next;
} item;

typedef struct cart {
    char ID[16];
    int is_open;
    item* first_item;
} cart;

typedef struct promo {
    int is_active;
    char prod_A[16];
    int min_qty_A;
    char prod_B[16];
    int percent_B;
} promo;
```
1.batch
   ID:搭配next_batch_ID的流水編號,區分不同時間進貨的同商品
   next:指向同商品下批貨的指標,將同商品庫存串成linked list

2.product
   batch_head:指向同商品最舊的一批庫存，結帳優先扣
   batch_tail:指向同商品最新的一批庫存，進貨往後接
3.item跟cart
   item的ID,quantity,next:記錄待購商品的商品編號和數量,用next把待購商品串成linked list
   cart的is_open:flag,標記固定長度的carts[10]陣列中的這個車位是使用中(1)還是閒置(0)
   cart的first_item:指向購物車第一個item
4.promo
   is_active:flag,表示現在有(1)無(0)促銷活動

![Data Structure Diagram](./Structure.jpg)


1.product結構有batch_head跟batch_tail兩個指標,每次進貨(import_stock())的新batch會接在tail,結帳(checkout_cart())則會從最舊的head開始扣

2.結帳(checkout_cart())時如果那批庫存沒了就把那個batch結點free掉,並更新product的batch_head指標。全部清除時從頭走訪Product串列先把底下的batch全部free掉之後在free那個product節點;走訪carts[10]陣列,針對使用中的購物車,從first_item開始free掉所有item

## 3. Key Logic

> Guide: Explain how your code does the parts below. Pseudocode or a few steps
> with function names is enough; do not repeat the assignment text.

### 3.1 IMPORT

> Guide: How do you split a stock file line into ID, name, quantity and unit cost,
> keeping the name exactly as given (including spaces)? How are batch IDs assigned,
> and what happens when the product already exists?

1.用fgets()讀取並用strstr()找### @@@ &&&的位子來分ID,name跟quantity,依next_batch_ID給批次編號。
2.用pcurrent指標找batch對應的商品,不存在會先建新的product節點,所以不管一開始商品存不存在,最後就是把batch接到pcurrent的batch_tail(如果是第一個batch還要讓batch_head指向它)。

### 3.2 CHECKOUT

> Guide: How do you make sure a failed CHECKOUT changes no stock or totals? How do you
> take stock by FIFO across several batches? How do you choose each gift?

1.先檢查可否合法結帳(算有沒有價格和總貨量夠不夠,跑第一輪item)再開始扣庫存(再跑一輪item)。
2.用qty記錄已經扣了多少,從batch_head開始扣,沒了就free 那個batch節點,更新batch_head,繼續往下一個batch扣。
3.找第一個有price和stock的商品->依序比較最舊batch價格成本差 ->扣庫存（送禮）或不送禮（立flag來判斷是沒得送還是不夠送）
### 3.3 SAVE and LOAD

> Guide: How does LOAD rebuild the lists with the same batch IDs and FIFO order? How
> do you read back a product name that contains spaces?

1.free all memory&初始化變數->讀取next_batch_ID ->讀取...->malloc()建立product節點->依序接好product（先讀先接就會照ID）->讀取... -> malloc()建立batch節點->讀取batch的ID直接存入 ->依序接好batch(找對應的product接上去，先讀先接就會照舊到新的順序(save是照ID存的))
2.用自訂讀取的字元集合fscanf(file_load, " %31[^\r\n]", new_p->name)來讀取包含空白的名稱(除了換行都讀)

### 3.4 Error Handling

> Guide: Where in your code is each error detected? If an ADD command has both a
> closed cart and an unknown product, which error do you print, and how does your
> code make sure of it? If LOAD cannot open the file, how do you make sure the
> current data stays unchanged?

1.ERR NO_PRODUCT
   set_price():一開始(如果一個商品都沒有)、找不到商品
   add_to_cart():找不到要加的商品
   query():一開始(如果一個商品都沒有)、找不到要查的商品
  ERR NO_CART
   add_to_cart():想加商品購物車不是啟用狀態
   checkout_cart():想結帳的購物車不是啟用狀態
  ERR NO_PRICE
   checkout_cart():結帳前的檢查階段發現有東西沒價錢
  ERR INSUFFICIENT <pid>
   checkout_cart():結帳前的檢查階段發現有東西存貨不夠
  ERR FILE_OPEN
   import_stock():想載入的檔案打不開
   load_data():想載入的檔案打不開
   save_data():無發創建新檔或打開要寫入的檔案
2.印ERR NO_CART,checkout_cart()的開頭就會先檢查那台車是不是啟用狀態
3.load_data()會先確認檔案可以開才free_all_memory()

## 4. Testing

> Guide: Paste the output of `./checker` for the submitted version. If you wrote your
> own tests, list a few and what each one checks; otherwise delete the table. If any
> test fails or any feature is missing, say so.

```text
PASS P01
PASS P02
PASS P03
PASS P04
PASS P05
PASS P06
PASS P07
PASS P08
PASS P09
PASS P10

Result: 10 of 10 tests passed.
```

| # | What it checks | Result |
| --- | --- | --- |
| 1 | echo $?檢查main是否回傳0 | Pass |
| 2 | Valgrind 檢查memory leak與越界存取 | Pass |
| 3 | 錯誤檢查順序與「失敗不改狀態」 | Pass |
| 4 | 贈品平手和負毛利與贈品缺貨 | Pass |
| 5 | 10台購物車上限重用與「共用庫存」競爭 | Pass |
| 6 | save/load 完整狀態覆蓋與批次編號延續 | Pass |
Known issues: None known

## 5. Problems and Fixes

> Guide: The problems that cost you the most time. Add more blocks as needed.

### Problem 1: 商品linked list設計不佳

- **Problem:** 做到後面發現沒照ID排列出現了許多麻煩
- **Cause:** 遇到商品目錄中尚未出現的商品要建新的product節點，原先是先讀先接
- **Fix:** 每次建立都插在正確的ID位置 imporrt_stock()

### Problem 2: 購物車陣列空洞和溢位

- **Problem:** 反覆開關購物車陣列就壞掉了
- **Cause:** 每接到指令就開一台車
- **Fix:** 每台cart有紀錄使否為啟用狀態的變數，每次都找到有空位的地方開啟購物車 create_carrt()

### Problem 3: 加待購商品時尋找商品的判斷漏洞

- **Problem:** 不存在的商品被當成存在
- **Cause:** 比對ID的迴圈停下有可能是「找到了」或者是「再比下去ID就太大了」（也就是沒找到）
- **Fix:** 需多一步if確認 add_to_cart()

### Problem 4: 四捨五入邏輯偏差

- **Problem:** 結帳金額算出來不對
- **Cause:** 每筆sub是加總後才四捨五入
- **Fix:** 等到全部加完再一次結算 checkout_cart()

## 6. AI Usage

> Guide: Required. If you did not use AI, write only "I did not use any AI tools in
> this project." and delete the rest of this section.
> Otherwise, fill in the table and add one row per main use.

| Item | Content |
| --- | --- |
| AI tools used | Gemini |
| Overall amount | 一直問(翻譯,debug,教學,生測資,優化) |

| # | What you used it for | What you adopted, changed or rejected | How you verified it |
| --- | --- | --- | --- |
| 1 | 翻譯 | 確認題目和這份report的主要訴求,讓我比較知道要做什麼 | 寫愈多再回去看題目就會看得懂了 |
| 2 | 確認想法 |把product跟item改成照ID連結的想法是和AI確認再執行的 | 讓它比較說明其他方法的優劣異同 |
| 3 | debug_更改購物車開啟邏輯 | 每台cart有紀錄使否為啟用狀態的變數，每次都找到有空位的地方開啟購物車 | 問清楚原因,起初是每接到指令就開一台車,這樣反覆開關就會超過10個位子還會有許多陣列空洞。題目也有說最多一次10台,所以它的方法較合適|
| 4 | 建議_checkout_cart()流程優化 |在確認購物車能否結帳的前置檢查順便找符合促銷的商品| 結帳時比較方便,一開始還寫到那邊就獲得此建議 |
| 5 | 建議_load_data()讀入含空白的名稱 |從fgets改用自訂讀取字元集合來讀|讓它比較兩者差異,後者確實方便許多|
| 6 | debug_其餘錯誤修正 | 幫我挑出很多很多的語法錯誤、變數名稱打錯、迴圈邊界和終止條件問題,變數生命週期等等 | 它會提供錯誤原因,邊看邊學,看多了還能找到自己的邏輯盲區|
| 7 | 額外測資生成 | 幾組比較特殊的測資設計 | 自己核對結果,發現gemini搞錯了送禮邏輯(可能因為我沒付費)|

