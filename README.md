# BigInt

Lorenzo D'Ambrosio - Progetto per l'esame di Advanced C++ del Master in Computer Game Development dell'università di Verona (AA 2025/2026)

Consegna: Design a class (or a class library) to handle unlimited integer operations. Provide the class standard overloaded arithmetic operators. Follow the rules "do as ints do"

## Rappresentazione

Segno + magnitudine in **base 10^9**: ogni limb è un `uint32_t` che contiene 9 cifre decimali, dal meno significativo al più significativo. Invarianti, ripristinate da `CheckZero()` dopo ogni operazione:

- la magnitudine non è mai vuota e non ha limb a zero in testa;
- lo zero ha magnitudine `{0}` e segno positivo: non esiste "-0".

Copia, move e distruttore sono generati dal compilatore (Rule of Zero): la classe possiede solo un `bool` e un `std::vector`.

### Compromesso tempo / spazio / accesso alle cifre

Ho confrontato la base scelta con la soluzione più ovvia, una cifra decimale per byte.

| | **Scelta attuale: base 10^9 in `uint32_t`** | Alternativa: 1 cifra decimale per `uint8_t` |
|---|---|---|
| Spazio | 4 byte ogni 9 cifre = 0.44 byte/cifra (1.07× il minimo teorico di 0.415) | 1 byte/cifra (2.4× il minimo) |
| Accesso alla cifra *i* | O(1): limb `i / 9`, poi al massimo 8 divisioni per 10 (`Digit(i)`) | O(1), un solo accesso |
| Parsing / stampa | O(cifre), a blocchi di 9; la stampa richiede il riempimento con zeri dei limb interni | O(cifre), immediati |
| `+`, `-` | O(n) con n limb, 9× meno iterazioni | O(n) con n cifre |
| `*` | O(n·m) con n, m limb: fino a 81× (9²) meno iterazioni del ciclo interno | O(n·m) con n, m cifre |
| Potenze di 2 (shift, bitwise) | `MulSmall`/`DivSmall` lavorano su 30 bit per passata | una cifra per volta |

Il prezzo della base 10^9 è un codice più delicato: serve `uint64_t` per i prodotti intermedi e gestire con cura i riporti (vedi i commenti in `DivSmall` e `MulSmall`).

## Semantica "come gli int"

- `/` tronca verso zero, `%` ha il segno del dividendo; vale sempre `a == (a / b) * b + a % b`.
- `>>` è aritmetico (arrotonda verso -∞, quindi `-7 >> 1 == -4` mentre `-7 / 2 == -3`); `<<` equivale a `* 2^n`.
- `& | ^ ~` usano il complemento a due con segno esteso all'infinito.
- `BigInt(long long)` è implicito: permette `z %= 5` e `x == 0` come con gli int.
- `explicit operator bool`: `if (x)` e `!x` funzionano, `int i = x;` no. Esiste anche l'unario `+`.

### Overload per `int` o conversione a `BigInt`?

La consegna chiede se fornire overload per gli int o convertire. Ho scelto la **conversione implicita** tramite `BigInt(long long)`: un solo overload per operatore invece di tre (`BigInt`/`BigInt`, `BigInt`/`int`, `int`/`BigInt`) e nessuna ambiguità tra overload. Il prezzo è un `BigInt` temporaneo per ogni operando intero, trascurabile rispetto al costo delle operazioni. Per far funzionare la conversione anche a sinistra (`5 + x`) gli operatori binari sono funzioni non membro (sezione seguente).

### Operatori: membri e non membri

- **Membri**: gli operatori che modificano l'oggetto (`+=`, `-=`, `*=`, `/=`, `%=`, `&=`, `|=`, `^=`, `<<=`, `>>=`, `++`, `--`) e gli unari (`-`, `+`, `~`).
- **Non membri**: tutti i binari simmetrici (`+ - * / %`, `& | ^`, `<< >>`, `== != < <= > >=`). Forma canonica: il primo operando è preso *per valore* e riusa l'operatore composto, ad esempio `BigInt operator+(BigInt lhs, const BigInt& rhs) { lhs += rhs; return lhs; }`.

Un operatore membro converte implicitamente solo l'operando destro, quindi `x + 5` compilerebbe e `5 + x` no. Le funzioni libere convertono entrambi i lati, come con gli int. Il primo operando per valore evita copie inutili quando è un temporaneo (`a + b + c`). Solo `==` e `<` sono `friend`, perché leggono segno e magnitudine; gli altri quattro confronti sono scritti con loro.

### Eccezioni

| Eccezione | Quando |
|---|---|
| `std::invalid_argument` | stringa vuota, senza cifre o con caratteri non numerici; vettore di bit vuoto; negativo che non entra nella larghezza richiesta in `ToFixedComplementTwo` |
| `std::domain_error` | divisione o modulo per zero; esponente negativo; `ToBase2` di un negativo; larghezza 0 o positivo che non entra in `ToFixedComplementTwo` |
| `std::length_error` | `pow` con risultato oltre `MaxPowDigits` cifre |
| `std::out_of_range` | `Digit(i)` con `i >= DigitCount()` |

### Potenza e protezione dal caso "w = pow(w, y)"

`pow(w, y)` con `y ≈ 3.5·10^27` produrrebbe un numero con circa 10^28 cifre: l'algoritmo per quadrature raddoppierebbe la taglia a ogni passo e il programma resterebbe bloccato fino a esaurire la RAM.
Prima di calcolare, `Pow` stima le cifre del risultato come `esponente · log10(|base|)` e, se superano `BigInt::MaxPowDigits` (1 000 000), lancia `std::length_error`. Le basi 0, 1 e -1 non sono limitate, perché il risultato non cresce mai.

## Complessità

n e m sono il numero di **limb** degli operandi (cifre decimali / 9).

| Operazione | Costo |
|---|---|
| `+`, `-`, confronti | O(n) |
| `++`, `--` | O(1) ammortizzato, O(n) nel caso peggiore (riporto lungo) |
| `*` | O(n·m) (algoritmo della scuola elementare) |
| `/`, `%` con divisore di un solo limb (< 10^9) | O(n), tramite `DivSmall` |
| `/`, `%` con divisore di più limb | O((n−m+1)·m) con costante ~60: per ogni limb del quoziente la cifra si cerca per bisezione (fino a 29 raddoppi e 30 sottrazioni del divisore) |
| `pow(b, e)` | O(log e) moltiplicazioni; il costo totale è dominato dall'ultima, circa O((n·e)²) |
| `<<`, `>>` di k bit | O(n·k/30): `MulSmall`/`DivSmall` per 2^30 alla volta |
| `&`, `\|`, `^` | O(n²): conversione in base 2 (n passate di `DivSmall` da 30 bit) e ritorno |
| `~`, `-` | O(n) |
| `ToString`, `<<` su stream, `>>` da stream | O(n) |

### Misure indicative (eseguite dall'AI)

**Queste misure sono state eseguite dall'AI (Claude), non da me.** Ha usato un benchmark scritto per l'occasione, che **non è incluso nel repository**, quindi i numeri non sono riproducibili con i file consegnati. Condizioni: build Release (`-O2`), una sola esecuzione per operazione, numeri casuali di 20 000 cifre (circa 2 200 limb); `/` usa un divisore di 10 000 cifre. Valgono come ordini di grandezza e rapporti tra operazioni, non come tempi assoluti: dipendono dalla macchina.

| Operazione | Tempo |
|---|---|
| `+` | 0.006 ms |
| `*` | 10 ms |
| `/` (divisore di 10 000 cifre) | 195 ms |
| `/ 5` | 0.015 ms |
| `<< 1000` | 0.15 ms |
| `>> 1000` | 0.47 ms |
| `&` | 71 ms |
| `ToString` | 0.16 ms |

La divisione tra numeri grandi costa circa 20 volte una moltiplicazione, in linea con la costante ~60 della tabella delle complessità. I bitwise restano i più lenti perché passano per la base 2.

## Limiti noti

- Moltiplicazione e divisione hanno complessità quadratica (niente Karatsuba né Knuth D).
- `<<` con shift molto grandi alloca di conseguenza (circa shift/30 limb): non c'è un limite, come per `std::vector`.

## Build e test

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/suite_tests
```

La suite (oltre 7000 controlli) è divisa per argomento:

| File | Contenuto |
|---|---|
| `test_IO.cpp` | costruttori, stringhe non valide, `ToString`, stream, `Digit`/`DigitCount` |
| `test_comparison.cpp` | i sei confronti, zero, bordi di base 10^9 |
| `test_arithmetic.cpp` | operatori aritmetici, int a sinistra, `explicit operator bool`, divisione a un limb, `pow` con guardia |
| `test_bitwise.cpp` | bitwise, shift, `ToBase2`/`ToBase10` ai confini dei blocchi da 30 bit |
| `test_prof.cpp` | l'esempio della consegna, riga per riga, con un'asserzione per ogni risultato |
| `test_randomized.cpp` | confronti con `long long` e identità algebriche su numeri casuali (semi fissi, riproducibili) | È stata eseguita anche con AddressSanitizer e UBSan, senza segnalazioni.
