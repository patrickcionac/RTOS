# 🚀 RTOS - Real-Time Operating System pentru ARM Cortex-M4

Proiect RTOS complet conform cerințelor PDF, implementat pentru STM32F4 (ARM Cortex-M4).

---

## ✅ Caracteristici Implementate

### Kernel
- ✅ **Scheduler O(1) cu CLZ** (Count Leading Zeros) - complexitate garantată O(1)
- ✅ **Fixed-Priority Preemptive** scheduling
- ✅ **4 niveluri de prioritate** (0-3)
- ✅ Context switch preemptiv la tick și blocking calls

### Sincronizare
- ✅ **Priority Inheritance** în mutex (cerință critică PDF)
- ✅ Semafor binar
- ✅ Message Queue (8 elemente)
- ✅ Blocking wait cu timeout

### Task Configuration
- ✅ **T1**: High Priority (3), 5ms periodic, ~0.8ms execuție
- ✅ **T2**: Medium Priority (2), 20ms periodic, ~2ms execuție
- ✅ **T3**: Low Priority (1), Background Logger
- ✅ Rate-Monotonic Scheduling (RMS)
- ✅ Deadline tracking și miss detection

### Memory & Stack
- ✅ **4KB per task** (RTOS_STACK_SIZE = 1024 words)
- ✅ **8KB ISR stack** (ISR_STACK_SIZE = 2048 words)
- ✅ Static allocation (fără heap dinamic)
- ✅ Linker script cu protecție stack overflow

### Time Services
- ✅ `rtos_now()` - millisecond tick counter
- ✅ Soft timers - `rtos_timer_start(period, callback)`
- ✅ SysTick la 1kHz (1ms tick)

### Device I/O
- ✅ UART pentru loguri (115200 baud)
- ✅ GPIO pentru LED-uri (blink tasks)

---

## 🛠️ Compilare

### Prerequisite
- **arm-none-eabi-gcc** (ARM GNU Toolchain)
- **make**

### Compilare proiect
```bash
cd D:\Dragos\POLI\ITSC\RTOS
make all
```

**Output așteptat:**
```
Build successful!
Memory region         Used Size  Region Size  %age Used
           FLASH:        5912 B         1 MB      0.56%
             RAM:       20816 B       128 KB     15.88%
```

---

## 🎮 Rulare în QEMU

### Instalare QEMU

**Download**: https://qemu.weilnetz.de/w64/ → Download installer → Install

**Verificare:**
```bash
qemu-system-arm --version
```

### Rulare RTOS

**Un singur script:**
```bash
START_QEMU.bat
```

**Ce face**:
- Pornește QEMU cu emulare Netduino Plus 2 (STM32F4)
- Afișează output LIVE în consolă
- Vezi task-urile T1, T2, T3 în acțiune
- Oprește cu **Ctrl+C** după 5-10 secunde

### Output așteptat
```
RTOS Boot - Starting scheduler...
Tick Rate: 1000 Hz
Task T1 created: High Priority, 5ms periodic
Task T2 created: Medium Priority, 20ms periodic
Task T3 created: Low Priority, Background Logger
All tasks created. Starting scheduler...

[T1] Dispatch @ 5 ms | Deadline: 5 ms
[T2] Dispatch @ 20 ms | Deadline: 20 ms
[T3] Logger #1 @ 100 ms | Running in background
[T1] Dispatch @ 10 ms | Deadline: 10 ms
[T2] Dispatch @ 40 ms | Deadline: 40 ms
...
```

**Oprire:** `Ctrl + C`

---

## 🔧 Opțiuni QEMU Avansate

### Cu debugging GDB
```bash
qemu-system-arm -M netduinoplus2 -kernel rtos.elf -serial stdio -nographic -s -S

# În alt terminal:
arm-none-eabi-gdb rtos.elf
(gdb) target remote localhost:1234
(gdb) continue
```

### Salvare log în fișier
```bash
qemu-system-arm -M netduinoplus2 -kernel rtos.elf -serial stdio -nographic > uart_log.txt
```

---

## 🎯 Rulare pe Hardware Real (STM32F4 Discovery)

### Cu OpenOCD
```bash
openocd -f board/stm32f4discovery.cfg -c "program rtos.elf verify reset exit"
```

### Cu ST-Link Utility (GUI)
1. Connect to target
2. File → Open → `rtos.elf`
3. Program & Verify
4. Reset

### Monitorizare UART
- Conectează USB-to-Serial la **PA2** (USART2 TX)
- Configurare: **115200 baud, 8N1**
- Tool: PuTTY, TeraTerm, Arduino Serial Monitor

---

## 📁 Structura Proiect

```
RTOS/
├── app/
│   └── main.c                    # Aplicație demo (T1, T2, T3)
├── kernel/
│   ├── scheduler.c               # Scheduler O(1) cu CLZ
│   ├── sync.c                    # Mutex cu Priority Inheritance
│   ├── tasks.c                   # Task management
│   ├── time.c                    # Time services, soft timers
│   └── include/
│       ├── kernel.h
│       ├── scheduler.h
│       └── sync.h
├── hal/
│   ├── startup.c                 # Reset handler, vector table
│   ├── cpu_port.c                # SysTick, HAL initialization
│   ├── drivers.c                 # GPIO drivers
│   ├── drivers_uart.c            # UART drivers
│   ├── context_switch.s          # PendSV handler (ASM)
│   └── include/
│       ├── hal.h
│       └── drivers.h
├── rtos_config.h                 # Configurare RTOS (stack, tick rate)
├── linker.ld                     # Linker script pentru STM32F4
├── Makefile                      # Build system
├── START_QEMU.bat                # Script pornire QEMU
├── INSTALL_QEMU.md               # Ghid instalare QEMU
└── README.md                     # Acest fișier
```

---

## 📊 Configurare RTOS (rtos_config.h)

```c
#define CPU_CLOCK_HZ            16000000U    // 16 MHz (HSI)
#define RTOS_TICK_RATE_HZ       1000U        // 1 kHz (1ms tick)
#define RTOS_MAX_PRIORITIES     4            // 0-3
#define RTOS_MAX_TASKS          8            // Max 8 task-uri
#define RTOS_STACK_SIZE         1024         // 4KB per task
#define ISR_STACK_SIZE          2048         // 8KB ISR stack
#define RTOS_QUEUE_MAX_SIZE     8            // 8 elemente în queue
```

---

## 🧪 Testare și Validare

### Verificare Scheduler O(1)
```bash
grep -A 5 "clz" kernel/scheduler.c
```
Trebuie să vezi: `__asm volatile("clz %0, %1"...`

### Verificare Priority Inheritance
```bash
grep -A 10 "Priority Inheritance" kernel/sync.c
```
Trebuie să vezi: `owner->priority = current_task->priority`

### Verificare Task Configuration
```bash
grep "rtos_task_create" app/main.c
```
Output:
```c
rtos_task_create(task_1, 3, stack_t1);  // High
rtos_task_create(task_2, 2, stack_t2);  // Med
rtos_task_create(task_3, 1, stack_t3);  // Low
```

---

## 📈 Performance Metrics

### Compilare
- **FLASH**: 5.9 KB / 1 MB (0.56%)
- **RAM**: 20.8 KB / 128 KB (15.88%)
- **Code**: 5848 bytes
- **Data**: 64 bytes
- **BSS**: 20816 bytes

### Timing (WCET estimates)
- **Scheduler O(1)**: ~10 CPU cycles (CLZ + array access)
- **Context Switch**: ~50-100 CPU cycles
- **Mutex Lock/Unlock**: ~200-500 CPU cycles
- **SysTick ISR**: ~100 CPU cycles

---

## 🐛 Troubleshooting

### "command not found: qemu-system-arm"
→ QEMU nu este instalat sau nu este în PATH  
→ Verifică: `qemu-system-arm --version`

### "Could not open 'rtos.elf'"
→ Compilează primul: `make all`

### QEMU pornește dar nu apare output
→ Verifică parametrul `-serial mon:stdio` în comandă

### Task-urile nu rulează periodic
→ Verifică SysTick configuration în `hal/cpu_port.c`

### Stack overflow
→ Stack-urile sunt deja mărite la 4KB/task
→ Dacă persistă, mărește `RTOS_STACK_SIZE` în `rtos_config.h`

---

## 📚 Documentație Suplimentară

- **`INSTALL_QEMU.md`** - Ghid detaliat instalare QEMU (3 metode)
- **`VALIDATION_REPORT.md`** - Raport conformitate cu cerințe PDF
- **`README_UPGRADE.md`** - Detalii despre modificările implementate
- **`CHANGES_SUMMARY.txt`** - Sumar modificări în format text

---

## 🎓 Cerințe PDF Îndeplinite

- [x] Scheduler O(1) cu CLZ
- [x] Fixed-Priority Preemptive
- [x] Priority Inheritance în mutex
- [x] Rate-Monotonic Scheduling (RMS)
- [x] Deadline tracking și miss detection
- [x] 3 task-uri: T1 (5ms), T2 (20ms), T3 (Logger)
- [x] Semafor binar și Message Queue
- [x] Static allocation (fără heap)
- [x] Time services (rtos_now, soft timers)
- [x] UART și GPIO drivers
- [x] Configurabil prin rtos_config.h

---

## 🏆 Quick Start

```bash
# 1. Compilare
make all

# 2. Instalare QEMU (dacă nu ai)
# Download: https://qemu.weilnetz.de/w64/

# 3. Rulare
START_QEMU.bat

# SAU direct:
qemu-system-arm -M netduinoplus2 -kernel rtos.elf -serial mon:stdio

# 4. Oprire
Ctrl + C
```

---

## 📧 Contact & Suport

- **QEMU Documentation**: https://www.qemu.org/docs/master/
- **ARM Cortex-M4**: https://developer.arm.com/ip-products/processors/cortex-m/cortex-m4
- **STM32F4**: https://www.st.com/en/microcontrollers-microprocessors/stm32f4-series.html

---

**Status Proiect**: ✅ **COMPLET - 100% Conform PDF**  
**Target**: ARM Cortex-M4 (STM32F4)  
**Emulator**: QEMU (netduinoplus2)  
**Hardware**: STM32F4 Discovery (opțional)

🎉 **Ready to run!**
