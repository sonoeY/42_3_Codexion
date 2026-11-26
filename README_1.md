*This project has been created as part of the 42 curriculum by soyamagu.*

# Codexion

## Description
- マルチスレッド環境における共有資源の管理と、安全な並行処理の設計を学ぶ課題

codextion における設定
- coder: multi thread
- dongle:　共有資源
- 安全なコード設計：
	- mutex を使った複数のスレッドからの同時アクセスを防ぐ排他制御の仕組み
	- dongle(共有資源)のデットロックを防ぐための順序処理
	- monitorによる監視とburn out処理

引数の意味・役割
- 引数の役割：./cpdexion [number_of_coders] [time_to_burnout] [time_to_compile] [time_to_debug] [time_to_refactor] [number_of_compiles_required] [dongle_cooldown] [scheduler]
- 出力の種類：
- [time] [coder id] has taken a dongle
- [time] [coder id] is compiling
- [time] [coder id] is debugging
- [time] [coder id] is refactoring
- [time] [coder id] burn out

I/O example
```bash
INPUT:
./codexion 3 1000 200 200 200 1 50 fifo

OUTPUT:
1 1 has taken a dongle
1 1 has taken a dongle
1 1 is compiling
201 1 is debugging
251 3 has taken a dongle
251 3 has taken a dongle
251 3 is compiling
402 1 is refactoring
451 3 is debugging
501 2 has taken a dongle
501 2 has taken a dongle
501 2 is compiling
651 3 is refactoring
701 2 is debugging

```
program 終了条件：
- いずれかのCoderがburnout、または全Coderが規定のコンパイル回数に到達

## Instructions

How to compile:
```bash
// compile
make

// remove object files
make clean

// remove object files and executable file
make fclean

// remove object files, executable file, and re-compile
make re

```

<!-- -pthread option
- -pthread は、コンパイラやリンカに対して、POSIXスレッドを使用するプログラムとしてビルドすることを指定するオプション
- -->

How to run program:
```bash
./codexion 3
```
[visualization] (https://codexion-visualizer.sacha-dev.me/)も合わせて使ってみてね

Error case:
- invalid param
- paramの数
- negative number or number of coder less than 1
- memory allocation
- initialize mutex
- generating thread
- failed to print log

Edge case:
```bash
// simple case

// fifo

// edf

// burn out
```

## Blocking cases handled

### Deadlock prevention & Coffman's conditions
- coffman's ４条件：
	- 相互排他（Mutual Exclusion）：
	- 保持しながら待機（Hold and Wait）：lockしたものは保持できてもできなくても必ずunlockして次の処理に進む仕組みにした。
	- 横取り不可（No Preemption）：dongle が取得できる条件を以下のように設定し、すべての条件が揃ったときのみdongleを取得できる仕組みにした。dongleが取得できないときはmutexをunlockして待機->確認を繰り返す仕組みにした。
		- 左右のdongleが使用されていない状態である
		- 左右のdongleがcooldown期間を超えている
		- コーダーが左右のdongleの使用待機列の先頭にいる。
	- 循環待機（Circular Wait）：id の小さい方から取得を試みることで、coder id 1のみ逆のdongleからの取得を試みる。偶数idは意図的にqueueへの追加を遅らせ隣がcompile するまで待つ体制が連続しないように構成した。
- ４条件がすべて同時に満たされたときにデットロックがおきる-> どれか１つでも破られていればOK
### Starvation prevention
- fifo(first in, first out) やedf（early deadline first）という基準を設けqueue（要素を取得する順番）を設け、隣同士のコーダーがスケジューラーに沿って優先度の高い順番に要素を取得する構図を作ることができる。
- 偶数idは意図的にqueueへの追加を遅らせることで、dongleを共有していないcoder同士が同時期にcompileすることができる仕組みにした。--> 一度にcompile できるcoder数が増え、コーダーが順番が回ってくるまで待ち続けるという仕組みを防げる。
### Cooldown handling
- dongle に次に使用可能になる時間（available_at）という変数を持たせて管理。
- release time + cooldown までの時間を図って保持させてから、要素をunlockする。
### Precise burnout detection
- monitor側による正確な時間の計算とburnout検知時のフラグ書き換え
- coder側：各段階（dongle get, compile, debug, refactor）の処理直前にflagを確認する処理を入れることで、処理を実行する前に止めることができる。
- time_to_OO などの実行時にflag確認->小刻みのusleepの組み合わせで構築し、他のコーダーがburnoutした際に可能な限り早くコーダースレッド処理を終わる仕組みにした。

### Log serialization
- ログ出力時に共通のmutex（mtx_log）を使う仕組みにした。他の人がmtx_logを使用中は、log出力ができないので、同時出力を防ぐことが可能。


## Thread synchronization mechanisms

### Synchronization primitives（使用したスレッド同期機構の説明）
- 使用した同期処理：pthread_mutex_t
// table
	pthread_mutex_t	mtx_stop: is_stopフラグの参照と更新。
	pthread_mutex_t	mtx_count: coders のcompile count更新と参照。
	pthread_mutex_t	mtx_log:　log出力時が同時におこらないように保護。
// dongle
	pthread_mutex_t	mtx_dgl: dongle 保持情報の参照・更新
- 何を保護したの？使用した目的？
### Shared resource management
- same mutex を介して扱うことで保護する仕組み
### Race condition prevention
- スケジュールによるqueueの順序並び替え
	- fifo : 先にリクエストを送った順番
	- edf : deadline (current time - last time of compile start がより長い方を優先)
- edf, same deadline だった場合のtie-breaker: id の小さい順方を優先。
### Thread-safe communication
- スレッドセーフとは、（マルチスレッド環境で複数のスレッドが同時に処理を実行したり共有データにアクセスしたりしても、データの破損や予期しない動作が起きない）構造・設計。
- coder <-> monitor 間で情報共有をする（同じ変数を参照・更新する）ときに、同じmutexをlockする仕組みにすることで同時アクセスを防ぎ他スレッドの干渉を受けずに変数にアクセスできる。
- ex: table->is_stop monitorによる更新・coderによる参照 どちらもpthread_mutex_t	mtx_stopで管理。

## Resources
### References
- [デットロックとコフマン条件]（https://qiita.com/gts/items/11a113cbb3eef893d9fe）
- [並行処理　vs　並列処理の違い ](http://blog.framinal.life/entry/2020/04/05/204055)
- [man gettimeofday](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [man pthread_mutex_destroy](https://pubs.opengroup.org/onlinepubs/9799919799/functions/pthread_mutex_destroy.html?utm_source=chatgpt.com)
- linux terminal man page
索引キーワード
<!-- キーワード
- 並行処理と並列処理
- デットロック：
- mutexとクリティカルセクション: 共通資源を参照・更新するときに共通のmutexでlockすることでマルチスレッドが同時にアクセスすることを防ぐ
- スレッド：OSがCPUに割り当てて実行する「処理の流れの最小単位」という概念・仕組みそのもの。
- POSIXスレッド（Pthreads）：LinuxやmacOSなどのUnix系OSで、そのスレッドを「作る・待つ・同期する」ための共通の命令セット（標準API仕様）。
 -->


### AI Usage
- コード・データ設計
	- [flow chart] 処理の組み立てロードマップの作成。タスクの細分化に。
	- [enum] enum使用方法理解
	- [struct] 構造体設計の考慮
	- [pthread] pthread 関数の使い方や失敗条件の確認
	- [heap理解] list と heapの比較構造の違いについて
- debbug
	- [fixing error] 処理エラー、norminette error、意図しなかった出力結果の原因探し
	- [定義漏れ] 未初期化部分の発見
	- [test] データ競合リスクのシュミレーション検証と確認
	- [check] 課題要件とのすり合わせ・確認