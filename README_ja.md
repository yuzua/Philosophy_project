*This project has been created as part of the 42 curriculum by skeita.*

## 概要

このプロジェクトは、Dining Philosophers problem（食事する哲学者の問題）の実装です。

複数の哲学者が円卓に座り、それぞれが「食事する」「眠る」「考える」を繰り返します。
食事をするには左右の2本のフォークが必要です。各フォークは mutex で表現され、
各哲学者はそれぞれ独立した thread として動作します。

この課題では、thread の同期、共有状態の保護、死亡判定、出力の排他制御、
リソース解放などを扱います。現在の実装では waiter 方式に近い制御層を置き、
哲学者がフォークを取りに行ってよいかを判断しています。これにより deadlock を
防ぎつつ、最後に食事してから時間が経っている哲学者を優先することで starvation を
起こしにくくしています。

## 使い方

コンパイル:

```sh
cc -Wall -Wextra -Werror philosopher.c -pthread
```

実行:

```sh
./a.out number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

引数:

- `number_of_philosophers`: 哲学者の人数。フォークの本数も同じです。
- `time_to_die`: 最後に食事を開始してから、死亡するまでの時間（ミリ秒）。
- `time_to_eat`: 食事にかかる時間（ミリ秒）。
- `time_to_sleep`: 睡眠にかかる時間（ミリ秒）。
- `number_of_times_each_philosopher_must_eat`: 任意引数。全員がこの回数以上食べるとシミュレーションを終了します。

実行例:

```sh
./a.out 1 800 200 200
./a.out 5 800 200 200
./a.out 5 800 200 200 7
./a.out 4 410 200 200
./a.out 4 310 200 100
```

## 技術的な方針

### このプロジェクトで学ぶ用語

- `thread`: 1つのプロセス内で並行して実行される処理の単位です。このプロジェクトでは、哲学者ごとに1つの thread を作成します。
- `mutex`: 共有データや共有リソースに同時アクセスされないようにするためのロックです。このプロジェクトでは、フォーク、出力、終了フラグ、食事時刻などを守るために使います。
- `race condition`: 複数の thread が同じデータを同時に読み書きし、実行タイミングによって結果が変わってしまう状態です。
- `deadlock`: 複数の thread が互いに相手の持っている lock の解放を待ち続け、処理が進まなくなる状態です。
- `starvation`: deadlock は起きていないものの、特定の thread だけが長時間リソースを得られない状態です。
- `livelock`: thread 同士が停止しているわけではないものの、互いに譲り合うような動作を繰り返し、結果として処理が進まない状態です。
- `monitor thread`: 哲学者 thread とは別に動き、死亡判定や食事回数の達成判定を行う監視用 thread です。
- `critical section`: 複数 thread から同時に実行されると困る処理範囲です。mutex で保護します。
- `resource hierarchy`: リソースに順序を付け、必ず決められた順番で lock することで deadlock の原因である循環待ちを防ぐ考え方です。このプロジェクトでは検討しましたが、最終的には waiter 方式に近い制御を採用しました。
- `odd/even fork ordering`: 哲学者の番号が奇数か偶数かによって、左右どちらのフォークを先に取るかを変える方式です。隣同士が同じ順序でフォークを取り合う状況を減らすために検討しました。
- `waiter`: 哲学者がフォークを取る前に、食事してよいかを判断する調停役です。この実装では `enter_waiter()` がその役割を持ちます。
- `semaphore`: 利用可能なリソース数を数で管理する同期機構です。この課題の mandatory では `pthread_mutex_t` を使い、semaphore 自体は使っていませんが、waiter や N-1 制限を理解するうえで関連する考え方です。

### C言語での thread の最小例

`pthread_create` で thread を作成し、`pthread_join` で終了を待ちます。

```c
#include <pthread.h>
#include <stdio.h>

void	*routine(void *arg)
{
	int	id;

	id = *(int *)arg;
	printf("thread %d is running\n", id);
	return (NULL);
}

int	main(void)
{
	pthread_t	thread;
	int			id;

	id = 1;
	pthread_create(&thread, NULL, routine, &id);
	pthread_join(thread, NULL);
	return (0);
}
```

### C言語での mutex の最小例

複数 thread が同じ変数を更新する場合、`pthread_mutex_lock` と
`pthread_mutex_unlock` で保護します。

```c
#include <pthread.h>

int				count = 0;
pthread_mutex_t	mutex;

void	*routine(void *arg)
{
	(void)arg;
	pthread_mutex_lock(&mutex);
	count++;
	pthread_mutex_unlock(&mutex);
	return (NULL);
}

int	main(void)
{
	pthread_t	t1;
	pthread_t	t2;

	pthread_mutex_init(&mutex, NULL);
	pthread_create(&t1, NULL, routine, NULL);
	pthread_create(&t2, NULL, routine, NULL);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_mutex_destroy(&mutex);
	return (0);
}
```

### 全体の流れ

```mermaid
sequenceDiagram
    participant Main
    participant Philosopher
    participant Waiter
    participant Monitor

    Main->>Main: validate_args()
    Main->>Main: init_table(), init_forks(), init_philos()
    Main->>Philosopher: pthread_create() for each philosopher
    Main->>Monitor: pthread_create() for monitor

    loop while stop_flag is false
        Philosopher->>Waiter: enter_waiter()
        Waiter-->>Philosopher: permission if both forks are available
        Philosopher->>Philosopher: lock forks
        Philosopher->>Philosopher: update last_meal_ms and meals_eaten
        Philosopher->>Philosopher: eat, unlock forks
        Philosopher->>Waiter: leave_waiter()
        Philosopher->>Philosopher: sleep and think
        Monitor->>Monitor: check_death()
        Monitor->>Monitor: all_philos_satisfied()
    end

    Main->>Main: join_threads()
    Main->>Main: cleanup_table()
```

### 各問題への対応

#### Deadlock への対応

全員が片方のフォークだけを持って、もう片方のフォークを待ち続けると deadlock が発生します。

この実装では、哲学者が直接フォークを取りに行く前に `enter_waiter()` を通ります。
`enter_waiter()` は `waiter_mutex` で保護された状態で、以下を確認します。

- 食事許可枠 `available_seats` が残っていること。
- `first_fork` と `second_fork` の両方が空いていること。
- より長く食事できていない哲学者を優先できていること。

該当箇所:

- `enter_waiter()`
- `leave_waiter()`
- `t_table.waiter_mutex`
- `t_table.fork_available`
- `t_table.available_seats`

#### Race condition への対応

複数の thread が `stop_flag`、`last_meal_ms`、`meals_eaten`、出力などを同時に触ると race condition が発生します。

この実装では、共有状態ごとに mutex を使って保護しています。

- `stop_flag`: `stop_mutex` で保護し、`get_stop_flag()` / `set_stop_flag()` からのみ操作します。
- `last_meal_ms` と `meals_eaten`: 各 philosopher の `meal_mutex` で保護します。
- 出力: `print_mutex` で保護し、ログが混ざらないようにします。
- waiter の判断: `waiter_mutex` で保護し、fork の空き状態を一貫して扱います。

該当箇所:

- `get_stop_flag()`
- `set_stop_flag()`
- `print_status()`
- `print_death()`
- `eat()`
- `read_last_meal()`
- `enter_waiter()`
- `leave_waiter()`

#### Starvation への対応

deadlock が起きなくても、特定の哲学者だけが食事できない状態が続くと starvation になります。

この実装では、waiter が食事許可を出すときに `last_meal_ms` を比較し、最後に食事してから時間が長い哲学者を優先します。これにより、直近で食べた哲学者が連続で優先されることを避けます。

該当箇所:

- `has_waiter_priority()`
- `read_last_meal()`
- `enter_waiter()`

#### 死亡判定への対応

monitor thread が定期的に全 philosopher の `last_meal_ms` を確認します。
現在時刻との差が `time_to_die` 以上になった場合、その philosopher は死亡したと判定されます。

死亡が検出されたら `stop_flag` を立て、通常ログがそれ以上出ないようにします。
死亡ログは `print_death()` で出力します。

該当箇所:

- `monitor_routine()`
- `check_death()`
- `print_death()`
- `set_stop_flag()`

#### 食事回数による終了への対応

任意引数 `number_of_times_each_philosopher_must_eat` が指定された場合、全 philosopher が指定回数以上食べたら simulation を終了します。

該当箇所:

- `all_philos_satisfied()`
- `monitor_routine()`

## 参考資料

- Dining Philosophers problem: https://en.wikipedia.org/wiki/Dining_philosophers_problem
- POSIX threads overview: https://man7.org/linux/man-pages/man7/pthreads.7.html
- `pthread_create`: https://man7.org/linux/man-pages/man3/pthread_create.3.html
- `pthread_mutex_lock`: https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html
- `gettimeofday`: https://man7.org/linux/man-pages/man2/gettimeofday.2.html
- `usleep`: https://man7.org/linux/man-pages/man3/usleep.3.html

## AI の利用について

このプロジェクトでは、AI を以下の用途で利用しました。

- resource hierarchy、odd/even fork ordering、waiter-style control などの同期方式の比較。
- race condition、starvation、ログ出力順、死亡判定の設計に関するレビュー。
- 通常ケース、境界ケース、不正入力ケースのテスト案の作成。
- README の構成案と文章作成。

最終的な実装方針、コード変更、テスト結果はプロジェクト作成者が確認しています。
