# 📂 Sesiuni QEMU - Output History

Acest folder conține output-ul salvat din toate rulările QEMU.

---

## 📋 **Fișiere**

Fiecare fișier reprezintă o sesiune de rulare:

```
output_session_1.txt    # Prima rulare
output_session_2.txt    # A doua rulare
output_session_3.txt    # A treia rulare
...
```

---

## 🔢 **Numerotare Automată**

`START_QEMU.bat` găsește automat următorul număr disponibil:
- Dacă există `output_session_5.txt`, următoarea va fi `output_session_6.txt`
- Numerotarea nu se resetează - crește continuu

---

## 📊 **Vizualizare**

### **În terminal:**
```bash
type sesiuni\output_session_1.txt | more
```

### **În Notepad:**
```bash
notepad sesiuni\output_session_1.txt
```

### **Primele 50 linii:**
```bash
Get-Content sesiuni\output_session_1.txt -First 50
```

---

## 🗑️ **Curățare**

### **Ștergere toate sesiunile:**
```bash
del sesiuni\output_session_*.txt
```

### **Ștergere folder complet:**
```bash
cd ..
rmdir /s /q sesiuni
```

Folderul va fi recreat automat la următoarea rulare.

---

## 📈 **Analiză**

### **Numără mesaje per task (sesiunea 1):**
```powershell
Select-String -Path "sesiuni\output_session_1.txt" -Pattern "^\[T1\]" | Measure-Object
Select-String -Path "sesiuni\output_session_1.txt" -Pattern "^\[T2\]" | Measure-Object
Select-String -Path "sesiuni\output_session_1.txt" -Pattern "^\[T3\]" | Measure-Object
```

### **Caută deadline miss-uri:**
```bash
Select-String -Path "sesiuni\output_session_1.txt" -Pattern "DEADLINE MISS"
```

---

**Acest folder este ignorat de Git** (vezi `.gitignore`)
