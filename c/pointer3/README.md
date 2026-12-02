# Double Pointer

> 포인터 변수를 가리키는 또 다른 포인터 변수

```c
int **pp = &p;
```

> 이중 간접참조를 통해서 다른 포인터 변수가 가르키는 변수에 접근

- `**p` : 포인터를 가르키는 포인터

- `&p` : 변수 `p` 의 주소


`pp` (이중 포인터)는 **`p`가 어디에 있는지 알려주는 화살표 / 메모**

---

## 포인터를 가르키는 포인터

1. 변수 선언
   
   ```c
   // 코드 선언
   int a = 508;
   int *p = &a;
   int **pp = &p;
   ```

   ```
   # 메모리
   +-----------+
   |   a=10    |   (0061FF1C)
   +-----------+
         ^
         |
   +-----------+
   |   p=&a    |   (0061FF18)
   +-----------+
         ^
         |
   +-----------+
   |   pp=&p   |   (0061FF14)
   +-----------+
   ```

2. 출력

    ```c
    // 값 출력
    printf("값 출력 - 변수 a 값 : %d\n", a);        // 508
    printf("값 출력 - *p 로 a 값 접근 : %d\n", *p); // 508
    printf("값 출력 - **pp 로 a 값 접근 : %d\n", **pp); // 508
    
    // 주소 출력 : 어디를 가리키고 있는지 확인
    printf("주소 출력 - 변수 a 의 주소 : %p\n", &a);  // 0061FF1C
    printf("주소 출력 - 포인터 p 의 값 (a의 주소) : %p\n", p);   // &a 와 같음
    printf("주소 출력 - 이중 포인터 pp 의 값 (p의 주소) : %p\n", pp); // &p 와 같음
    
    // 각자의 주소 : 다 다름
    printf("각자의 주소 - 포인터 p 의 주소 : %p\n", &p);  // 0061FF18
    printf("각자의 주소 - 이중 포인터 pp 의 주소 : %p\n", &pp); // 0061FF14 
    ```

   
| 주소 | 변수 | 저장값 |
| :--- | :--- | :--- |
| `0061FF1C` | `a` | `508` |
| `0061FF18` | `p` | `0061FF1C` (`a`의 주소) |
| `0061FF14` | `pp` | `0061FF18` (`p`의 주소) |

3. 그림으로 표현

   ```
   [변수] <-- [포인터] <-- [이중 포인터]
    a       p (가리킴)    pp (가리킴)
   ```

---

## 이중 포인터를 쓰는 이유

1. 동적 메모리 배열 (2차원 배열) 할당에 필수적

   **동적 메모리로 2차원 배열 생성** -> 이중 포인터 이용

   ```c
   int row = 2, col = 3;
   int **arr;
   
   // row 메모리 할당
   arr = (int **)malloc(sizeof(int*) * row);
   
   // col 메모리 할당
   for(int i = 0; i < row; i++) {
      arr[i] = (int *)malloc(sizeof(int) * col);
   }
   
   // 값 초기화
   for(int i = 0; i < row; i++) {
      for(int j = 0; j < col; j++) {
            arr[i][j] = (i+1) * 10 + j;
      }
   }
   
   for(int i = 0; i < row; i++) {
      for(int j = 0; j < col; j++)
            printf("%d ", arr[i][j]);
      printf("\n");
   }

   // 메모리 해제
   for(int i = 0; i < row; i++) {
      free(arr[i]);
   }
    
   free(arr);
   ```

2. 포인터를 인자로 전달하여 원본 포인터 변수 자체를 바꾸고 싶을 때

   ```c
   // 포인터 변수를 변경하는 함수
   void change(int **pp) {
      static int b = 999;
      *pp = &b;
   }

   // ...

   printf("변경 전 : %d\n", *p); // 508

   change(pp); // p가 b를 가리키게 변경

   printf("변경 후 : %d\n", *p); // 999
   ```

3. 다차원 구조체 관리를 할 때, ex) 링크드리스트

   ```c
   typedef struct Node {
      int data;
      struct Node *next;
   } Node;

   void insert(Node **head, int data) {
      Node *newNode = (Node*)malloc(sizeof(Node));
      newNode->data = data;
      newNode->next = *head;
      *head = newNode;
   }

   void print(Node *head) {
      while(head) {
            printf("%d -> ", head->data);
            head = head->next;
      }
      printf("NULL\n");
   }
   
   int main(void) {
      Node *head = NULL;

      insert(&head, 10);
      insert(&head, 20);
      insert(&head, 30);

      print(head);  // 30 -> 20 -> 10 -> NULL

      return 0;
   }
   ```

---

## 이중 포인터 vs 배열 포인터 (`int **p` vs `int (*p)[N]`)

두 선언 모두 대괄호 `[i][j]`로 접근할 수 있어 혼동하기 쉽지만, 가리키는 대상의 타입과 메모리 구조, 포인터 연산 단위가 다름

- `int **p` (이중 포인터): 포인터(`int *`)를 가리키는 포인터, 흔히 `malloc`으로 행 포인터 배열을 만든 뒤 각 행을 따로 할당할 때 쓰며, 행 간 메모리가 연속되지 않을 수 있음

- `int (*p)[N]` (배열 포인터): 크기가 N인 int 배열(`int[N`]`) 전체를 가리키는 포인터. 고정 열 크기 N을 가진 2차원 배열이나 단일 연속 블록을 N개 단위로 묶어 볼 때 적합


| 구분 | `int **pp` (이중 포인터) | `int (*pa)[N]` (배열 포인터) |
| :--- | :--- | :--- |
| **가리키는 대상** | `int *` (포인터 변수/배열 원소) | `int[N]` (원소 N개짜리 1차원 배열) |
| **메모리 배치** | 포인터 배열과 각 행이 따로 떨어질 수 있음 | 한 행(N개 int)이 연속 배치됨 |
| **sizeof(*ptr)** | `sizeof(int *)` (32비트 4B, 64비트 8B) | `sizeof(int) * N` (4 * N 바이트, int 4B 기준) |
| **ptr + 1 이동 크기** | `sizeof(int *)` 만큼 이동 | `sizeof(int) * N` 만큼 이동 (다음 행으로 이동) |


```c
int arr2d[2][3] = {
    {1, 2, 3},
    {4, 5, 6}
};

int (*pa)[3] = arr2d; // arr2d(크기 3인 int 배열 2개)를 가리키는 배열 포인터
// pa + 1 은 int 3개(12바이트, int 4바이트 기준)만큼 이동해 {4, 5, 6} 행을 가리킴

int *rows[2] = { arr2d[0], arr2d[1] };
int **pp = rows;      // int* 배열의 시작을 가리키는 이중 포인터
// pp + 1 은 포인터 크기(4바이트 또는 8바이트)만큼 이동해 rows[1]을 가리킴
```


---

## 참고

- [코딩도장 - 31.6 이중 포인터 사용하기](https://dojang.io/mod/page/view.php?id=1738)

- [wikidocs - 이중 포인터](https://wikidocs.net/258817)

- [블로그 참조 - 지미뉴트론 개발일기(포인터, 이중포인터 개념, 실습 예제 완벽 이해)](https://jimmy-ai.tistory.com/54)

- [블로그 참조 - better-tomorrow(포인터의 포인터에 대한 이해)](https://better-tomorrow.tistory.com/entry/%ED%8F%AC%EC%9D%B8%ED%84%B0%EC%9D%98-%ED%8F%AC%EC%9D%B8%ED%84%B017-1-%ED%8F%AC%EC%9D%B8%ED%84%B0%EC%9D%98-%ED%8F%AC%EC%9D%B8%ED%84%B0%EC%97%90-%EB%8C%80%ED%95%9C-%EC%9D%B4%ED%95%B4)

- [블로그 참조 - 호이돌(2중 포인터와 배열 포인터, 배열 포인터의 원리)](https://blog.naver.com/qkrghdud0/220860847274)

- [블로그 참조 - Wanggo Gyul Story(이중 포인터(double pointer) 이해하기 in C)](https://wanggonya.tistory.com/71)

- [블로그 참조 - 까망 하르망(포인터의 포인터(이중 포인터))](https://zoosso.tistory.com/815)

- [블로그 참조 - operationcoding(C언어 기초#11 이중포인터, 함수포인터, 배열포인터, void포인터)](https://operationcoding.tistory.com/26)

- [블로그 참조 - 알쓸신잡 classic 코딩 로그(포인터 개념 (6): 이중 포인터)](https://classic-griver.tistory.com/29)