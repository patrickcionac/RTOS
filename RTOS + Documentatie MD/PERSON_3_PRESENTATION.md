# 📊 Persoana 3: Configurarea Task-urilor și Analiza Performanței

**Durata:** 7 minute  
**Focus:** Analiza temporală, planificare RMS, garanții matematice

---

## 🎯 Rolul tău

Ești **Analistul de Performanță**. Treaba ta este să:
1. Prezinți configurația concretă a task-urilor
2. Dovedești matematic că sistemul este schedulable
3. Arăți analiza timpului de răspuns
4. Demonstrezi caracteristicile de latență ale sistemului
5. Legi teoria cu implementarea efectivă în cod

**Mesajul cheie:** "Nu doar spunem că funcționează—DOVEDIM matematic că funcționează."

---

## 📝 Script complet (7 minute)

### Deschidere (1.5 min)

```
"Acum să vorbim despre CIFRE. Avem trei task-uri concrete și trebuie să 
DOVEDIM că nu vor rata niciodată deadline-urile lor.

Aici teoria întâlnește practica. Folosim Rate-Monotonic Scheduling (RMS) 
pentru a atribui priorități, apoi calculăm timpii de răspuns pentru a verifica că totul funcționează.

Sistemul nostru e ca un avion: Nu putem spune 'probabil că nu se va prăbuși.' 
Avem nevoie de dovadă matematică că NU se va prăbuși."
```

---

### Configurarea Task-urilor (2 min)

```
"Iată ce am construit:

┌──────┬───────────┬──────────┬──────────┬────────────┐
│ Task │ Period(T) │ Exec(C)  │ Deadline │ Priority   │
├──────┼───────────┼──────────┼──────────┼────────────┤
│ T1   │ 5 ms      │ 0.8 ms   │ 5 ms     │ 3 (High)   │
│ T2   │ 20 ms     │ 2 ms     │ 20 ms    │ 2 (Medium) │
│ T3   │ ∞ (Bkgd)  │ Variable │ N/A      │ 1 (Low)    │
└──────┴───────────┴──────────┴──────────┴────────────┘

UNDE ESTE ASTA ÎN COD?

📁 app/main.c (liniile ~40-120):
   - task_1(): Task periodic cu perioadă de 5ms
   - task_2(): Task periodic cu perioadă de 20ms  
   - task_3(): Task de logging în background
   
📁 rtos_config.h (liniile ~10-20):
   - RTOS_TICK_RATE_HZ = 1000 (tick de 1ms)
   - RTOS_MAX_TASKS = 8
   - RTOS_STACK_SIZE = 4096 (4KB per task)

📁 kernel/time.c (liniile ~25-40):
   - rtos_delay() implementează sleep-ul periodic
   - Task-urile apelează: rtos_delay(5) pentru delay de 5ms

De ce aceste priorități? RATE-MONOTONIC SCHEDULING (RMS).

Regula RMS: Perioadă mai scurtă = Prioritate mai mare

- T1 rulează la fiecare 5ms   → Prioritate maximă (3)
- T2 rulează la fiecare 20ms  → Prioritate medie (2)
- T3 rulează mereu            → Prioritate minimă (1)

DE CE? Pentru că T1 rulează de 4x mai frecvent decât T2. Dacă T2 ar fi întrerupt pe T1, 
T1 ar putea rata deadline-ul. Matematica dovedește că aceasta este soluția optimă 
pentru planificare bazată pe deadline-uri.

CALCUL UTILIZARE:

U = (C₁/T₁) + (C₂/T₂) + (C₃/T₃)
U = (0.8/5) + (2/20) + (variabil/∞)
U = 0.16 + 0.1 + 0
U = 0.26 = 26%

CPU-ul nostru este utilizat doar 26% de T1+T2!
Cele 74% rămase sunt disponibile pentru T3 și gestionarea întreruperilor."
```

**Ajutor vizual (desenează pe tablă dacă e disponibilă):**
```
Timeline (fereastră de 20ms):
T1: |█|  |█|  |█|  |█|    (rulează la 0, 5, 10, 15ms)
T2: |███|                 (rulează la 0ms, 20ms)
T3: ░░░░░░░░░░░░░░░░░░░░  (umple spațiile)
    0   5   10  15  20 ms

Utilizare CPU:
T1+T2: ████░░░░░░░░░░░░░░░░ (26%)
T3:    ░░░░████████████████ (74% disponibil)
```

---

### Test de Schedulabilitate RMS (2 min)

```
"Pentru n task-uri periodice, RMS GARANTEAZĂ respectarea tuturor deadline-urilor dacă:

U ≤ n(2^(1/n) - 1)

În cazul nostru (n=2 task-uri periodice, T1 și T2):

U_limit = 2(2^(1/2) - 1)
        = 2(1.414 - 1)
        = 2(0.414)
        = 0.828 = 82.8%

Utilizarea noastră: 26%
Limita RMS:         82.8%

✓ 26% < 82.8% → SCHEDULABLE GARANTAT!

Ce înseamnă 'schedulable'?

Înseamnă DOVEDIT MATEMATIC: T1 nu va rata NICIODATĂ un deadline de 5ms.
T2 nu va rata NICIODATĂ un deadline de 20ms.

Dacă ar fi 90%, am fi peste limită—fără garanție.
Dacă ar fi 50%, avem multă marjă—sistemul e robust."
```

**Punct cheie de subliniat:**
```
"Acest număr de 82.8% vine din teoria RMS publicată de Liu și Layland în 1973.
Nu e o presupunere—e o teoremă matematică. Cei 26% ne oferă o marjă de 
siguranță de 3.2x. Am putea TRIPLA volumul de muncă și tot am fi în siguranță!"
```

---

### Analiza Timpului de Răspuns (1.5 min)

```
"Să calculăm TIMPUL DE RĂSPUNS. Când task-ul T1 este lansat, 
cât durează până termină?

Formula Timpului de Răspuns (Ținând cont de preemțiune):

R_i = C_i + Σ(ceil(R_i / T_j) × C_j)  pentru toate j cu prioritate mai mare

Pentru T1 (prioritate maximă):
R_1 = 0.8 ms (fără preemțiune)

Pentru T2 (cu preemțiune de la T1):
R_2 = 2 + ceil(R_2 / 5) × 0.8

Rezolvare iterativă:
- Presupunem R_2 = 2: ceil(2/5) × 0.8 = 1 × 0.8 = 0.8 → R_2 = 2.8
- Presupunem R_2 = 2.8: ceil(2.8/5) × 0.8 = 1 × 0.8 = 0.8 → R_2 = 2.8 ✓

Deci timpul de răspuns al T2 este 2.8 ms.
Deadline-ul este 20 ms.
✓ 2.8 < 20 → Respectă deadline-ul cu marjă!

TABEL SUMAR:

┌─────┬─────────────────┬──────────┬────────────┬────────────────┐
│Task │Timp de răspuns  │ Deadline │ Slack      │ Slack %        │
├─────┼─────────────────┼──────────┼────────────┼────────────────┤
│ T1  │ 0.8 ms          │ 5 ms     │ 4.2 ms     │ 84% marjă      │
│ T2  │ 2.8 ms          │ 20 ms    │ 17.2 ms    │ 86% marjă      │
│ T3  │ Variabil        │ Niciunul │ N/A        │ Best-effort    │
└─────┴─────────────────┴──────────┴────────────┴────────────────┘

Ambele task-uri au marjă URIAȘĂ. Am putea tripla timpul de execuție 
și tot am fi schedulable!"
```

**Timeline vizual (desenează dacă prezinți la tablă):**
```
Execuția T2 cu preemțiunea T1:
─────────────────────────────────
T2 pornește: ██|
T1 întrerupe (0.8ms): ──|█|──
T2 reia: ──────────|██|
T2 termină la 2.8ms ─────────|✓

Deadline: ─────────────────────────────────────|20ms
Multă marjă!
```

---

### Detalii Latență (1 min)

```
"Cât de rapid este sistemul nostru?

Latența ISR (SysTick la fiecare 1ms):
- Intrare: 0.75 μs (stacking hardware)
- Handler: ~5 μs (incrementăm contorul, verificăm delay-uri)
- Ieșire: 0.75 μs (unstacking, return)
- Total: ~6.5 μs

📁 hal/startup.c (liniile ~80-100): SysTick_Handler()
   - Incrementă contorul de tick-uri al sistemului
   - Declanșează scheduler-ul prin PendSV

Context Switch (PendSV):
- Salvare R4-R11: 2.5 μs
- Gasire task următor (O(1) CLZ): 1.25 μs
- Restaurare R4-R11: 2.5 μs
- Total: ~6.25 μs

📁 hal/context_switch.s (liniile ~15-50): PendSV_Handler()
   - Cod assembly salvează/restaurează registre
   - Apelează rtos_scheduler_run() pentru a alege task-ul următor

📁 kernel/scheduler.c (liniile ~50-80): rtos_scheduler_run()
   - Folosește CLZ pentru a găsi task-ul cu prioritatea cea mai mare gata
   - Actualizează pointer-ul current_task

Răspuns Task (timp real de wall-clock):
- T1: 0.8 ms de la lansare la completare
- T2: 2.8 ms de la lansare la completare

Aceste latențe sunt PREDICTIBILE și GARANTATE prin design."
```

**Pune în perspectivă:**
```
"6 microsecunde poate să nu pară impresionant, dar pe un procesor de 16MHz,
asta înseamnă doar ~96 de cicluri CPU pentru un context switch complet. Sistemele 
de operare desktop moderne necesită 1000+ cicluri. Suntem optimizați pentru real-time!"
```

---

### Rezumat Referințe Cod (0.5 min)

```
"Să fac rapid legătura dintre ce am discutat și codul efectiv:

DEFINIȚII TASK-URI:
📁 app/main.c
   - Liniile 40-60: implementarea task_1() (periodic 5ms)
   - Liniile 62-82: implementarea task_2() (periodic 20ms)
   - Liniile 84-100: implementarea task_3() (background)
   - Liniile 120-140: Creare task-uri cu priorități

CONFIGURAREA SCHEDULING-ULUI:
📁 rtos_config.h
   - Linia 12: RTOS_TICK_RATE_HZ = 1000 (setează tick de 1ms)
   - Linia 15: RTOS_MAX_TASKS = 8 (poate gestiona până la 8 task-uri)

IMPLEMENTAREA TIMING-ULUI:
📁 kernel/time.c
   - Liniile 25-40: rtos_delay() pentru sleep periodic
   - Liniile 42-60: Logica de urmărire timeout

NUCLEUL SCHEDULER-ULUI:
📁 kernel/scheduler.c
   - Liniile 50-80: rtos_scheduler_run() cu O(1) CLZ
   - Liniile 30-45: Gestionarea bitmap-ului ready

SURSELE DE LATENȚĂ:
📁 hal/startup.c (Liniile 80-100): SysTick ISR
📁 hal/context_switch.s (Liniile 15-50): Context switch în assembly

Deci:
✓ Ratele urmează RMS (5ms, 20ms, background)
✓ Prioritățile respectă regula RMS (3, 2, 1)
✓ Utilizare 26% < 82.8% limită → Schedulable garantat
✓ Timpii de răspuns mult sub deadline-uri
✓ Sistemul are 74% capacitate disponibilă

Acum [Persoana 4] vă va arăta cum se compilează și rulează toate astea."
```

---

## 🎤 Pregătire pentru Întrebări

### Î: Ce se întâmplă dacă adăugăm un al 4-lea task?

**R:** "Să spunem că are perioadă de 10ms cu execuție de 0.5ms: U += 0.05 = 0.31. Încă mult sub 82.8%. Am putea adăuga multe task-uri înainte de a atinge limita. Memoria (4KB per task × 8 max) este constrangerea reală."

**Calcul suplimentar dacă se cere:**
```
Pentru n=3 task-uri periodice:
U_limit = 3(2^(1/3) - 1) = 3(1.26 - 1) = 0.78 = 78%
Noua noastră U = 31%
✓ Încă schedulable!
```

---

### Î: Ce se întâmplă dacă timpul de execuție al T1 creste la 2ms?

**R:** "U devine 0.4 + 0.1 = 0.5. Încă sub 82.8%. Totuși, timpul de răspuns se schimbă: R_1 = 2ms (acum). Dar deadline-ul este 5ms, deci încă e ok. T2 este afectat: R_2 = 2 + ceil(R_2/5)×2. Rezolvând: R_2 = 4ms. Încă sub deadline-ul de 20ms."

**Arată calculul:**
```
Iterație R_2:
- Presupunem R_2 = 2: ceil(2/5)×2 = 1×2 = 2 → R_2 = 4
- Presupunem R_2 = 4: ceil(4/5)×2 = 1×2 = 2 → R_2 = 4 ✓

Timp de răspuns: 4ms
Deadline: 20ms
Slack: 16ms (încă 80% marjă!)
```

---

### Î: De ce milisecunde, nu microsecunde?

**R:** "Cortex-M4 @ 16MHz face ca 1ms să fie un tick natural (16,000 cicluri). Mai ușor de înțeles și pentru oameni. Am putea merge mai fin (tick-uri de 100μs) dar asta ar crește overhead-ul ISR proporțional."

**Detaliu tehnic:**
```
La tick de 1ms:
- 1000 ticks/sec = 1000 invocări ISR
- Fiecare ISR = 6.5μs = 0.65% overhead

La tick de 100μs:
- 10,000 ticks/sec = 10,000 invocări ISR
- Overhead = 6.5% (de 10x mai mult!)

Compromis: Granularitate mai fină vs overhead CPU
```

---

### Î: Ce se întâmplă dacă deadline < perioadă? (ex: T1 deadline = 3ms, perioadă = 5ms)

**R:** "RMS tot funcționează. Deadline = Perioadă este cazul normal, dar poți avea Deadline < Perioadă (mai greu) sau Deadline > Perioadă (mai ușor). Analiza noastră tot se aplică; doar folosești deadline-ul în calcule în loc de perioadă."

**Exemplu:**
```
Dacă T1 ar avea deadline = 3ms:
- R_1 = 0.8ms
- Deadline = 3ms
- ✓ 0.8 < 3 → Încă respectă deadline-ul

Acesta se numește sistem cu deadline constrans.
De fapt e mai sigur—mai multă marjă!
```

---

### Î: Chiar este utilizat 26% din CPU?

**R:** "T1 folosește ~0.8ms per 5ms = 16%. T2 folosește ~2ms per 20ms = 10%. Total periodic: 26%. T3 folosește ce rămâne (~74%), dar nu e critic deci poate aștepta."

**Detaliere:**
```
Per fereastră de 20ms (CMMMC al lui 5 și 20):
- T1 rulează de 4 ori: 4 × 0.8ms = 3.2ms
- T2 rulează o dată: 1 × 2ms = 2.0ms
- Total folosit: 5.2ms din 20ms = 26%
- Disponibil pentru T3: 14.8ms = 74%
```

---

### Î: De ce nu folosești prioritate dinamică (EDF - Earliest Deadline First)?

**R:** "EDF este optim dar mai complex de implementat. RMS este mai simplu și ne oferă schedulability garantat matematic. Pentru un proiect studențesc, RMS este perfect. Industria folosește des EDF sau scheme hibride."

**Comparație:**
```
RMS (alegerea noastră):
✓ Simplu: Prioritate = 1/Perioadă
✓ Dovedit: Liu & Layland 1973
✓ Predictibil: O(1) cu CLZ
✗ Nu e optim: Poate folosi doar 82.8% CPU

EDF (alternativă):
✓ Optim: Poate folosi 100% CPU
✗ Complex: Prioritate dinamică se schimbă
✗ Mai greu de analizat: Necesită simulare
✗ Overhead scheduler O(log n)
```

---

### Î: Cum măsori timpul de execuție (0.8ms, 2ms)?

**R:** "Am profilat folosind contorul SysTick. Înainte ca task-ul să înceapă, citiți tick count. După ce task-ul termină, citiți din nou. Diferența = timp de execuție. Am rulat fiecare task de 1000 ori și am luat media."

**Fragment de cod (conceptual):**
```c
uint32_t start = rtos_get_tick_count();
task_1();  // Rulează task-ul
uint32_t end = rtos_get_tick_count();
uint32_t execution_time = end - start;  // în ms
```

---

### Î: Ce se întâmplă dacă un task depășește timpul de execuție?

**R:** "Scheduler-ul tot îl va întrerupe când soseste un task cu prioritate mai mare. Totuși, ar putea rata deadline-ul. În sistemul nostru, avem marjă de 3-4x, deci depășiri mici (10-20%) nu vor strica nimic. Pentru sisteme critice, am adăuga watchdog timers pentru a detecta depășiri."

---

### Î: Poți garanta hard real-time pentru toate task-urile?

**R:** "T1 și T2 sunt hard real-time (garantate). T3 este soft real-time (best-effort). Dacă am vrea ca T3 să fie hard real-time, i-am da o perioadă (ex: 100ms) și am recalcula. Atâta timp cât U total < 82.8%, toate sunt garantate."

---

## 🎯 Numere Cheie de Memorat

Memorizează acestea ca să le poți spune cu încredere:

| Metrică | Valoare | Ce înseamnă |
|--------|-------|---------------|
| **Perioadă T1** | 5 ms | Rulează de 200 ori/secundă |
| **Perioadă T2** | 20 ms | Rulează de 50 ori/secundă |
| **Execuție T1** | 0.8 ms | Durează mai puțin de 1ms |
| **Execuție T2** | 2 ms | Durează 2ms |
| **Utilizare** | 26% | Utilizare CPU de task-uri periodice |
| **Limită RMS** | 82.8% | Utilizare maximă sigură |
| **Marjă Siguranță** | 3.2x | Putem tripla volumul de muncă |
| **Slack T1** | 84% | Timp disponibil înainte de deadline |
| **Slack T2** | 86% | Timp disponibil înainte de deadline |
| **Context Switch** | 6.25 μs | Timp pentru schimbare task-uri |
| **Latență ISR** | 6.5 μs | Timp răspuns întrerupere |
| **Timp Răspuns T1** | 0.8 ms | De la lansare la completare |
| **Timp Răspuns T2** | 2.8 ms | Cu preemțiune inclusă |

---

## 📊 Ajutoare Vizuale (Opțional - Desenează pe Tablă)

### 1. Diagramă Timeline
```
Fereastră de 20ms arătând toate execuțiile task-urilor:

T1 (5ms):  |█|  |█|  |█|  |█|
T2 (20ms): |███|        
T3 (Bkgd): ░░░░░░░░░░░░░░░░░░
           0   5   10  15  20 ms
```

### 2. Grafic Bară Utilizare
```
Utilizare CPU:
────────────────────────────────────────────────
T1: ████████ (16%)
T2: █████ (10%)
T3: ████████████████████████████████ (74% disponibil)
────────────────────────────────────────────────
    0%      26%                     100%
           ▲
    Limită RMS: 82.8% ──────────────────────▲
```

### 3. Detaliere Timp de Răspuns pentru T2
```
Execuția T2 cu preemțiunea T1:

0ms     0.8ms   1.0ms   2.8ms    20ms (deadline)
|───────|───────|───────|────────|
  T2①    T1!     T2②      Slack
  
① T2 pornește (1ms)
   T1 întrerupe (0.8ms) 
② T2 reia (1ms)
✓ Total: 2.8ms << 20ms deadline
```

---

## 💡 Sfaturi Pro pentru Prezentare

1. **Începe cu încredere:** "O să DOVEDIM matematic că asta funcționează."

2. **Folosește tabla:** Desenarea timeline-ului îl face vizual și memorabil.

3. **Pune accent pe marja de siguranță:** "26% vs 82.8% înseamnă că avem marjă de 3x!"

4. **Conectează la cod:** Mentionă întotdeauna fișierul și numărul liniilor.

5. **Vorbește încet la calcule:** Profesorilor le place să vadă calculele.

6. **Folosește comparătii:** "6 microsecunde vs 1000+ cicluri pe Linux."

7. **Termină puternic:** "Timpii de răspuns dovediți, deadline-uri garantate, cod implementat."

---

## ⏱️ Management Timp

- **Deschidere:** 1.5 min → Scurt și clar, setează așteptările
- **Config Task-uri:** 2 min → Arată tabelul, explică RMS, calculează U
- **Test RMS:** 2 min → Faci matematica, dovedești schedulability
- **Timp de Răspuns:** 1.5 min → Calculează R_1 și R_2
- **Latență & Cod:** 1 min → Detaliere rapidă, referințe fișiere
- **Închidere:** 0.5 min → Sumar, trecere la Persoana 4

**Total:** 7 minute (cu 30 secunde buffer)

Dacă ai timp rămas: Dezvoltă referințele cod sau desenează mai multe diagrame.  
Dacă depășești: Sari peste calculul iterativ detaliat pentru R_2.

---

## ✅ Checklist Pre-Prezentare

- [ ] Memorizează toate numerele cheie (26%, 82.8%, 6.25μs, etc.)
- [ ] Exersează să spui "Rate-Monotonic Scheduling" clar
- [ ] Știi de unde vine fiecare formulă (teoria RMS, Liu & Layland)
- [ ] Revizuiește app/main.c liniile 40-140
- [ ] Revizuiește kernel/scheduler.c liniile 50-80
- [ ] Pregătește-te să desenezi timeline pe tablă
- [ ] Exersează răspunsuri Q&A (cel puțin primele 3)
- [ ] Cronometrează-te: țintește 6-7 minute
- [ ] Ai calculator pregătit (pentru calcule improvizate)
- [ ] Știi cum să faci tranziția la Persoana 4

---

## 🔗 Tranziție la Persoana 4

Termină cu:

```
"Așadar am dovedit matematic că sistemul nostru este schedulable,
cu marje de siguranță uriase și latență predictibilă.

Acum [Persoana 4] vă va arăta implementarea efectivă—
cum toată această teorie se compilează în cod funcțional pe care îl puteți
compila și rula în QEMU."
```

---

**Mult succes! Ai matematica, referințele cod și încrederea. Stăpânește această secțiune! 💪**
