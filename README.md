# Sienne Staigas: SEERC 2026 team ref

[KACTL](https://github.com/kth-competitive-programming/kactl)'den hazırlandı. Güncel hali: **[team-ref.pdf](team-ref.pdf)**

PDF'i elle derlemeye gerek yok. Her düzenlemeden birkaç dakika sonra kendiliğinden yenilenir.

## Düzenleme

- **Tek dosya:** dosyayı GitHub'da aç, sağ üstteki kaleme bas, değiştir, **Commit changes** de.
- **Birkaç dosya birden:** repo sayfasındayken klavyede `.` tuşuna bas. Tarayıcıda VS Code açılır.

Kodlar `content/` içinde, her bölüm bir klasör. Hangi kodun hangi sırayla basılacağı o klasördeki `chapter.tex`'te yazar:

```latex
\kactlimport{FenwickTree.h}
```

| Yapmak istediğin | Nasıl |
|---|---|
| Kod eklemek | Dosyayı klasöre koy, `chapter.tex`'e bir `\kactlimport{...}` satırı ekle |
| Kod çıkarmak | `chapter.tex`'teki satırın başına `%` koy. Dosyayı silme, geri gerekebilir |
| Kodu değiştirmek | `.h` ya da `.py` dosyasını düzenle |
| Formül, açıklama eklemek | `chapter.tex`'e LaTeX olarak yaz |
| Sondaki Techniques listesi | `content/appendix/chapter.tex` |

## C++ kodu eklemek

```cpp
/**
 * Author: Berk
 * Description: Ne yaptığı, İngilizce ve kısa. Alt çizgi \_ diye yazılır.
 * Usage: sort_array(a)
 * Time: O(N \log N)
 */
#pragma once

void sort_array(vector<int>& a) {
	sort(a.begin(), a.end());
}
```

`Author` ve `Description` zorunlu, ötekiler isteğe bağlı.

## Python kodu eklemek

Aynısı, yalnızca açıklama `"""` içinde. Satır başlarındaki `*` kalmalı:

```python
"""
 * Author: Faruk
 * Description: Reads all the numbers in the input.
 * Time: O(N)
"""
import sys
numbers = list(map(int, sys.stdin.read().split()))
```

`chapter.tex`'e `\kactlimport{ReadNumbers.py}` yazılır. Açıklamasız, olduğu gibi basmak için `\kactlimport[-l rawpy]{ReadNumbers.py}`.

Python kodları `content/various/` klasörüne konabilir.

## Kurallar

- Kapak hariç **en çok 25 sayfa**. Sayfa sayısı her derlemeden sonra **Actions** sekmesinde yazar.
- Satırlar en çok **63 karakter**, girinti tab (PDF'te 2 boşluk). Uzun satır alt satıra kayar.
- Kod dosyalarında Türkçe karakter (ç, ğ, ı, ö, ş, ü) kullanma, derlenmez.
- C++ kodlarında macro yok. `N`, `MOD`, `n`, `arr[N]` tanımlı sayılıyor.

## PDF yenilenmezse

**Actions** sekmesinde son satırda kırmızı çarpı varsa üstüne tıkla, hata **Build the PDF** adımında yazar. Çoğunlukla sebep `Description` içindeki `_`, `%`, `&` ya da `#` işaretidir. Önlerine `\` koy.

## Kendi bilgisayarında derlemek (isteğe bağlı)

`pdflatex` ve `python3` kuruluysa:

```bash
./build.sh
```
