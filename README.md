# CACHE SIMULATOR - C++17

## 1. Chuc nang
- Quan ly du lieu theo cap Key-Value.
- PUT: them moi hoac cap nhat du lieu.
- GET: tim trong Cache; neu miss thi tim trong BackingStore va nap lai Cache.
- Thay the phan tu khi Cache day bang LRU, LFU hoac FIFO.
- Thong ke Hit, Miss, Eviction va Hit Rate.
- Luu/nap BackingStore tu file `data/backing_store.txt`.
- Xu ly Key rong, capacity khong hop le va policy khong hop le.

## 2. Cau truc
- `CacheEntry`: mot phan tu Key-Value va metadata.
- `BackingStore`: kho du lieu goc.
- `ReplacementPolicy`: lop co so truu tuong.
- `LRU`, `LFU`, `FIFO`: cac lop ke thua, cai dat chinh sach thay the.
- `PolicyFactory`: tao policy theo ten.
- `Cache`: dieu phoi get/put/eviction.
- `CacheStatistics`: thong ke.

## 3. Build bang CMake
Mo terminal tai thu muc goc project:

```bash
cmake -S . -B build
cmake --build build
```

Chay:
- Windows: `.uild\Debug\CacheSimulator.exe` (Visual Studio generator)
- MinGW/Makefiles: `.uild\CacheSimulator.exe`

Nen chay chuong trinh tu thu muc goc project de duong dan `data/backing_store.txt` dung.

## 4. Build nhanh bang g++
Tai thu muc goc project:

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o CacheSimulator
```

Chay tren Windows PowerShell:
```powershell
.\CacheSimulator.exe
```

## 5. Kich ban thu
1. Chay chuong trinh, capacity = 2, policy = LRU.
2. GET `student` (miss neu Cache moi rong, doc tu BackingStore).
3. GET `student` lan nua (hit).
4. GET `age` (nap vao Cache).
5. GET `score` (Cache day, kich hoat eviction).
6. Xem Cache va thong ke.
7. PUT `city` voi value `Hanoi`; luu file; thoat va chay lai.

## 6. Ghi chu thiet ke
- `put()` su dung write-through: cap nhat ca BackingStore va Cache.
- `remove()` chi xoa khoi Cache; du lieu goc van con trong BackingStore va co the duoc nap lai.
- Frequency tang khi GET hit trong Cache. Mot lan nap tu BackingStore khong duoc tinh la Cache hit.
- Neu LFU co nhieu phan tu cung frequency, phan tu co `lastAccessTime` cu hon duoc chon.
- LRU/FIFO/LFU deu chon victim tu metadata trong CacheEntry; khong can duy tri mot ban sao danh sach rieng.
