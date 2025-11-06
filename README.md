Patientenverwaltung mit Priority Queue**

---

## 🧩 **Ziel des Projekts**

Das Programm modelliert eine **Notaufnahme-Verwaltung**, in der Patienten nach ihrer **Behandlungspriorität** geordnet in einer Warteschlange (`PrioQueue`) verwaltet werden.  
Es soll möglich sein, Patienten hinzuzufügen, die gesamte Liste anzuzeigen, den Patienten mit der höchsten Priorität zu behandeln (zu entfernen) und die Liste zu löschen.

Das Programm verwendet **objektorientierte Programmierung (OOP)** mit **Vererbung**, **Polymorphie**, **dynamischer Speicherverwaltung** und einer **menügesteuerten Benutzeroberfläche**.

---

## 🧱 **Klassendiagramm (logisch)**

```
+----------------------+
|       Cell           |  <-- Basisklasse
+----------------------+
| - next: Cell*        |
| - before: Cell*      |
| + GetNext()          |
| + SetNext()          |
| + GetBefore()        |
| + SetBefore()        |
| + GetPrio()          |
| + GetName()          |
| + Display() (virtual)|
+----------------------+
           ▲
           │
    +-------------+
    |   ListEl    |  <-- Patient (Basis)
    +-------------+
    | - m_Name    |
    | - m_Prio    |
    +-------------+
    | + Display() |
    +-------------+
           ▲
           │
    +--------------+
    |  ExtListEl   |  <-- Patient mit Anamnese
    +--------------+
    | - m_Anamnese |
    +--------------+
    | + Display()  |
    +--------------+

+--------------------------------+
|         PrioQueue              |
+--------------------------------+
| - m_FirstElement: Cell*        |
+--------------------------------+
| + Insert() (3 Überladungen)    |
| + DeleteMax()                  |
| + Display()                    |
| + Prior()                      |
| + CopyAll()                    |
| + DeleteAll()                  |
| + CloneNode()                  |
+--------------------------------+
```

---

## ⚙️ **Funktionsweise der `PrioQueue`**

Die Klasse `PrioQueue` ist eine **doppelt verkettete, sortierte Liste**,  
bei der die Patienten nach **absteigender Priorität** sortiert sind.  
Das bedeutet:

- Der **höchstpriorisierte Patient steht vorne (Head)**.
    
- Neue Patienten werden **automatisch an der richtigen Stelle eingefügt**.
    
- Es **dürfen keine doppelten Prioritäten** existieren.
    

---

### 🔹 **Wichtige Methoden**

|Methode|Zweck|Beschreibung|
|---|---|---|
|**`Prior(unsigned int prio)`**|Bestimmt Einfügeposition|Sucht das Element, das direkt vor einem neuen Patienten mit gegebener Priorität steht. Wenn die Priorität schon existiert, wird das vorhandene Element zurückgegeben.|
|**`Insert(...)`**|Einfügen neuer Patienten|Drei Varianten:1. Übergabe eines bestehenden `Cell*`2. Übergabe von `(prio, name)` → erstellt `ListEl`3. Übergabe von `(prio, name, anamnese)` → erstellt `ExtListEl`Das Element wird sortiert eingefügt.|
|**`DeleteMax(std::string& nameOut)`**|Behandelt den vordersten Patienten|Entfernt das erste Element (höchste Priorität) und gibt den Namen zurück.|
|**`Display()`**|Gibt die gesamte Warteschlange aus|Durchläuft die Liste von oben nach unten und ruft das polymorphe `Display()` jeder Klasse auf.|
|**`CopyAll(const PrioQueue& rhs)`**|Tiefe Kopie|Erstellt eine exakte Kopie einer anderen Queue.|
|**`DeleteAll()`**|Speicherbereinigung|Löscht alle Elemente aus der Queue und gibt Speicher frei.|
|**`CloneNode(const Cell* src)`**|Hilfsmethode|Erstellt typsichere Kopien (erkennt, ob `ListEl` oder `ExtListEl`).|

---

## 🧠 **Polymorphes Verhalten**

Die Methode `Display()` ist **virtuell**, d. h. beim Aufruf über einen `Cell*`-Zeiger  
entscheidet der tatsächliche Objekttyp (`ListEl` oder `ExtListEl`),  
welche Ausgabe erfolgt.

Beispiel:

```cpp
Cell* c1 = new ListEl("Peter Parker", 15);
Cell* c2 = new ExtListEl("Bruce Wayne", 100, "Schwer verletzt");

c1->Display();  // zeigt nur Name + Priorität
c2->Display();  // zeigt Name + Priorität + Anamnese
```

---

## 🧮 **Anwendungslogik (`Main.cpp`, `Function.cpp`, `Menu.cpp`)**

Das Hauptprogramm (`main()`) erzeugt eine `PrioQueue` und füllt sie initial mit Beispielpatienten.  
Danach wird über `Function::InitializeApp()` das Konsolenmenü gestartet.

### **Ablauf:**

1. `main()` legt die `queue` an und fügt Patienten hinzu.
    
2. `InitializeApp()` ruft `Manager::UI::Menu(queue)` auf.
    
3. `Menu()` zeigt ein interaktives Menü im Terminal.
    
4. Benutzer kann:
    
    - Patienten hinzufügen (`Insert`)
        
    - Patienten anzeigen (`Display`)
        
    - Patienten mit höchster Priorität behandeln (`DeleteMax`)
        
    - Alle Patienten löschen (`DeleteAll`)
        
    - Programm beenden
        

---

### **Beispielhafte Menüausgabe**

```
==============================
   Patienten-Warteschlange
==============================
1. Neuen Patienten hinzufügen
2. Notfallpatient (mit Anamnese)
3. Patienten mit höchster Priorität behandeln
4. Alle Patienten anzeigen
5. Alle Patienten löschen
6. Programm beenden
==============================
Auswahl:
```

---

## 📋 **Programmlogik bei Einfügen**

```cpp
queue.Insert(105, "Der Joker", "Hat noch mehr auf die Fresse bekommen");
queue.Insert(100, "Bruce Wayne", "Hart auf die Fresse bekommen");
queue.Insert(25, "Tony Stark");
```

Die interne Liste wird sortiert als:

```
1. Der Joker (105)
2. Bruce Wayne (100)
3. Tony Stark (25)
```

---

## 🧹 **Speicherverwaltung**

Alle Patienten werden mit `new` erstellt (dynamisch).  
Beim Löschen (`DeleteAll()` oder `DeleteMax()`) werden sie mit `delete` freigegeben.  
Dadurch entstehen keine Speicherlecks.

---

## 🧰 **Zusätzliche Komponenten**

### 🔹 `ArrayManager.cpp`

Enthält ältere Hilfsfunktionen zur Verwaltung eines Arrays von Patienten.  
Diese wurden ursprünglich für eine andere Implementierung genutzt  
und sind für die aktuelle `PrioQueue` nicht mehr zentral relevant.

### 🔹 `Function.cpp`

Initialisiert die Konsole (UTF-8-Encoding) und ruft das Menü auf.

### 🔹 `Menu.cpp`

Implementiert das interaktive Benutzer-Menü.  
Jede Auswahl ruft die entsprechenden Methoden der `PrioQueue` auf.

### 🔹 `ListeEl.cpp` / `ExtListEl.cpp`

Definieren die konkreten Patiententypen und deren Ausgabe.

---

## 📘 **Wesentliche OOP-Konzepte**

|Konzept|Umsetzung|
|---|---|
|**Vererbung**|`ExtListEl` erbt von `ListEl`, welches wiederum von `Cell` erbt.|
|**Polymorphie**|Virtuelle Methode `Display()` für dynamische Typauswahl.|
|**Datenkapselung**|Private Member (z. B. `m_Prio`, `m_Name`) mit Getter/Setter.|
|**Dynamische Speicherverwaltung**|Manuelles `new` / `delete`, kontrolliert durch `DeleteAll()`.|
|**Sortierte Einfüge-Logik**|Patienten werden automatisch nach Priorität eingeordnet.|
|**Referenzübergabe im Menü**|Eine Queue-Instanz wird durch das Programm weitergereicht (kein Duplikat).|

---

## ✅ **Fazit**

Das Projekt ist eine **vollständige, objektorientierte Simulation** einer Prioritätswarteschlange für Notfallpatienten.  
Es demonstriert sauber:

- dynamische Datenstrukturen (verkettete Liste),
    
- Vererbung & Polymorphie,
    
- korrekte Speicherverwaltung,
    
- Benutzermenü mit Live-Interaktion.
    

---

### **Kurz gesagt:**

> Du hast ein **vollständig lauffähiges, strukturiertes und OOP-konformes Verwaltungssystem** gebaut,  
> das die Wartelogik einer Notaufnahme softwaretechnisch exakt abbildet –  
> inklusive Sortierung, Duplikatvermeidung, Polymorphie und menügesteuerter Bedienung.


