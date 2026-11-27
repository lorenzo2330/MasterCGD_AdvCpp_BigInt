# BigInt

Lorenzo D'Ambrosio - Progetto per l'esame di Advanced C++ del Master in Computer Game Development dell'università di Verona (AA 2025/2026)

Consegna: Design a class (or a class library) to handle unlimited integer operations. Provide the class standard overloaded arithmetic operators. Follow the rules "do as ints do"

### Compromesso tempo / spazio / accesso alle cifre

| | Scelta attuale (1 cifra decimale per byte) | Alternativa (base 10^9 in `uint32_t`) |
|---|---|---|
| Accesso alle cifre | O(1), banale | richiede divisioni per potenze di 10 |
| Parsing / stampa | immediati | più elaborati |
| Spazio | 1 byte per cifra (~2.4x il minimo teorico) | ~0.45 byte per cifra |
| Moltiplicazione | O(n·m) con costanti alte | stesso ordine, ~80x meno operazioni elementari |
| Bitwise | richiedono conversione in base 2 (≈ O(n²)) | idem |

### Semantica "come gli int"
- `/` tronca verso zero, `%` ha il segno del dividendo; vale `a == (a / b) * b + a % b`.
- `>>` è aritmetico (arrotonda verso −∞); `<<` equivale a `* 2^n`.
- `& | ^ ~` usano il complemento a due con segno esteso all'infinito.
- Divisione o modulo per zero: `std::domain_error`. Stringa non valida: `std::invalid_argument`.

## Complessità (n, m = numero di cifre)

| Operazione | Costo |
|---|---|
| `+`, `-`, confronti | O(n) |
| `*` | O(n·m) |
| `/`, `%` | O(n·m) |
| `pow(b, e)` | O(log e) moltiplicazioni |
| `<<`, `>>` | costo di `*` o `/` per 2^k |
| `&`, `\|`, `^` | ≈ O(n²) |





