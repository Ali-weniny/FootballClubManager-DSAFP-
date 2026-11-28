# Football Club Manager (Data Structures Project - C)

نظام إدارة نادي كورة بلغة C يغطي منهج الـ Data Structures بالكامل (Console).

## التشغيل
- Linux / Mac: `make` ثم `./football_manager`
- Windows (MinGW): شغّل `build.bat` ثم `football_manager.exe`
- أو مباشرة: `gcc -std=c99 -o football_manager *.c`
- **نصيحة:** اختار رقم `20` من القائمة لتحميل بيانات تجريبية جاهزة.

## ربط المنهج بالمشروع
| الفصل | الملف | الاستخدام |
|---|---|---|
| Ch2 Complexity | `complexity.c` | عدّ عمليات حقيقي: Array vs Linked List + جدول Big-O |
| Ch3 Arrays | `player.c` | مصفوفة اللاعبين، بحث خطي (ID/اسم)، دمج مصفوفتين (squad + loan)، 2D array للتشكيلة 4-3-3 |
| Ch3 Pointers | `player.c`, `main.c` | تعديل اللاعب بالـ pointer، التشكيلة مصفوفة 2D من `Player*`، `malloc` في الدمج |
| Ch4 Stack | `stack.c` | Push/Pop/Peek/IsEmpty/IsFull، Overflow/Underflow: Undo للتبديلات + سجل الأحداث |
| Ch4 Infix/Postfix | `rating.c` | تقييم اللاعب من معادلة: infix -> postfix بالـ stack ثم evaluation |
| Ch5 Linked List | `linkedlist.c` | جدول مباريات الموسم + دكة البدلاء (إضافة في الآخر، traversal، حذف، free) |

## هيكل الملفات
`main.c` (القائمة) · `player.*` · `stack.*` · `linkedlist.*` · `rating.*` · `complexity.*` · `util.*` (إدخال آمن)

## Big-O
| العملية | التعقيد |
|---|---|
| الوصول لعنصر في array | O(1) |
| الوصول للعقدة رقم i في list | O(n) |
| Linear search | O(n) |
| إضافة في أول array / list | O(n) / O(1) |
| إضافة في آخر list (بدون tail) | O(n) |
| Stack push/pop/peek | O(1) |
| Insertion sort (الدمج) | O(n²) |
| Infix -> Postfix وتقييمه | O(n) |

## ملاحظات
- كل `malloc` بيتفحص، وكل الذاكرة بتتحرر قبل الخروج (اتجرب بـ valgrind: 0 leaks).
- معادلة التقييم: المتغيرات `g` أهداف، `a` تمريرات، `c` كروت، `s` سرعة. الافتراضي `(g*4+a*3)-c`.
