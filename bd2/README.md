# Coffee Shop POS — Бие даалт №2 (`bd2`)

## 1. Төслийн нэр
**Coffee Shop POS** (Кофе шопын бүртгэл ба борлуулалтын консол систем)

## 2. Шийдэх асуудал
Кофе шопын өдөр тутмын үйл ажиллагаанд бүтээгдэхүүний нэр, үнэ, үлдэгдэл тоог бүртгэх, шинэчлэх, хайх, үнээр эрэмбэлэх, захиалга авах үед үлдэгдлийг автоматаар хасах болон нийт борлуулалтын тайланг хурдан гаргахад консол орчны энэ систем тусална. Мөн өгөгдлийг файлд хадгалж, программыг дахин нээхэд өмнөх мэдээлэл хэвээр хадгалагдах нөхцөлийг хангана.

## 3. Бие даалт №1-ээс өргөжүүлж нэмсэн зүйлс
Хэрэв Бие даалт №1-ийг үргэлжлүүлэн өргөжүүлж байгаа бол дараах гол өөрчлөлт, нэмэлтүүд хийгдсэн:
- Энгийн хувьсагчуудын оронд `Butegduun` `struct` болон бүтцийн массив ашиглан олон бүтээгдэхүүний мэдээллийг нэг дор зохион байгуулсан.
- Бүх логикийг `main` дотор биш, тусдаа функцүүдэд (`butegduunNemeh`, `jagsaaltHarah`, `butegduunZasah`, `hailtByNer`, `eremblehUne`, `zahialgaAvah`, `tailanHarah`) задалсан.
- `butegduun.txt` файл ашиглан эхлэхэд өгөгдөл уншиж, гарахад хадгалдаг болгосон.
- `buhelTooUnshih` болон `murUnshih` функцээр буруу төрлийн оролт, сөрөг тоо, хоосон/хориотой тэмдэгттэй нэрээс хамгаалсан.
- `niitTulburRekurs` рекурсив функцээр нийт төлбөрийг боддог болгосон.

## 4. Ажиллуулах команд
Linux / macOS / Git Bash / MinGW (GCC) орчинд `bd2/` хавтас дотор ажиллуулах команд:

```bash
gcc main.c -Wall -Wextra -o pos
./pos
```

Windows дээр `pos.exe` үүсгэх бол:

```bash
gcc main.c -Wall -Wextra -o pos.exe
.\pos.exe
```

## 5. Жишээ гаралт

```text
Shine medeeleltei ehlej baina.

========== COFFEE SHOP POS ==========
1. Buteegdehuun nemeh
2. Buteegdehuunii jagsaalt
3. Buteegdehuun zasah
4. Nereer haih
5. Uneer erembleh
6. Zahialga avah
7. Borluulaltiin tailan
0. Garah
=====================================
Songoltoo oruulna uu: 1
Buteegdehuunii ner: Americano
Une: 6000
Uldegdel too: 20
Buteegdehuun amjilttai nemegdlee!

Songoltoo oruulna uu: 6
Buteegdehuunii ID: 1
Heden shirheg avah ve: 2
Americano zahialagdlaa!
Dahin buteegdehuun avah bol 1, bolih bol 0: 0

Songoltoo oruulna uu: 7

===== BORLUULALTIIN TAILAN =====
1. Une: 6000, Too: 2, Niit: 12000 tugrug
--------------------------------
Niit borluulalt: 12000 tugrug
Zahialgiin mur: 1

Songoltoo oruulna uu: 0
Medeelel amjilttai hadgalagdlaa.
Program duuslaa. Bayarlalaa!
```

## 6. Техникийн шаардлага ↔ Функцийн хүснэгт

| № | Техникийн шаардлага | Холбогдох функц / хэсэг | Тайлбар |
|---|---|---|---|
| 1 | `struct` ба `struct`-ийн массив | `Butegduun`, `main()` (`buteegdehuun[MAX_BUTE]`) | Бүтээгдэхүүний нэр, үнэ, үлдэгдлийг бүтцээр хадгална |
| 2 | Дор хаяж 5 функц, прототиптэй; `main` 40 мөрөөс хэтрэхгүй | Бүх функцийн прототип ба `main()` | 11 функцтэй, `main()` нь цэсийн `switch` урсгалыг удирдана |
| 3 | `switch` + давталттай цэс, «Гарах» хүртэл ажиллана | `main()` (`do-while` + `switch`) | `0` (`Garah`) сонгох хүртэл ажиллана |
| 4 | `string.h`-ийн дор хаяж 2 функц | `murUnshih`, `butegduunNemeh`, `hailtByNer`, `eremblehUne` | `strcspn`, `strlen`, `strchr`, `strcmp`, `strcpy` ашигласан |
| 5 | Хайлт ба эрэмбэлэлт | `hailtByNer()`, `eremblehUne()` | Нэрээр хайж, үнээр өсөх дарааллаар эрэмбэлнэ |
| 6 | Дор хаяж 1 рекурсив функц | `niitTulburRekurs()` | Захиалгын мөрүүдийн нийлбэрийг рекурсээр бодно |
| 7 | `struct` эсвэл массивыг заагчаар дамжуулж өөрчлөх | `ugugdulUnshih(..., int *n)`, `butegduunNemeh(..., int *n)`, `zahialgaAvah(..., int *zahialgaToo)` | Тоолуур болон массивын өөрчлөлтийг заагчаар дамжуулна |
| 8 | Файл: эхлэхэд ачаалж, гарахад хадгална | `ugugdulUnshih()`, `ugugdulHadgalakh()` | `fopen`, `fscanf`, `fprintf` ашиглан `butegduun.txt`-тэй ажиллана |
| 9 | Буруу оролтод программ унахгүй | `buhelTooUnshih()`, `murUnshih()`, ID/үлдэгдлийн шалгалт | `fgets` + `strtol` болон хязгаарын шалгалтаар хамгаална |

## 7. Тайлбар бичлэгийн холбоос
- **Бичлэгийн холбоос:** `[Энд YouTube (Unlisted) эсвэл OneDrive-ийн холбоосоо оруулна уу]`