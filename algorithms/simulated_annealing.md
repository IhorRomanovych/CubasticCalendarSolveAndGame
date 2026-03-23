# Алгоритм 5: Simulated Annealing (Імітація відпускання)

## 🎯 Що це таке?

Уявіть, що ви нагріваєте метал у вогні, а потім повільно охолоджуєте. Коли метал гарячий — його атоми рухаються хаотично. Коли він охолоджується — вони впорядковуються у найкращу структуру! **Simulated Annealing** робить те саме, тільки для пазлів!

## 📖 Пояснення для дітей

### Уявіть гру з кульками в коробці

У вас є коробка з кульками різних розмірів:
- 🔴 Червона кулька велика
- 🔵 Синя кулька середня
- 🟢 Зелена кулька маленька

**Завдання:** Розставити всі кульки так, щоб вони не перекривались!

### Початковий стан (гарячий!)

```
[🔴][🔴]  ← перекриття!
[🔵][🟢]
```

**Що робимо?**
1. 🌡️ **Нагріваємо** — кульки починають хаотично рухатись
2. 🎲 **Випадково міняємо** місцями кульки
3. ❓ **Перевіряємо**: чи краще стало?

### Охолодження (поступове впорядкування)

```
Початок (гаряче):
[🔴][🔵]  ← багато перекриттів
[🟢][🔴]     score: -50

Міняємо кульки:
[🔴][🔵]  
[🟢][🔴]  ← те саме, але score: -48 (краще!)

Охолоджуємо:
[🔴][🔵]  
[🟢][🔴]  ← score: -30

Ще охолоджуємо:
[🔴][🔵]  
[🟢][🔴]  ← score: -10 (майже ідеально!)

Остаточне охолодження:
[🔴][ ]  
[🔵][🟢]  ← score: 0 (ідеально!)
```

## 🔧 Як це працює для нашого пазлу?

### Крок 1: Початковий стан (гарячий)

Створюємо **випадкову** розстановку фігурок:

```python
initial_state = {
    Фігурка 1: [3, 3],  # випадкова позиція
    Фігурка 2: [0, 5],  # випадкова позиція
    ...
}
```

### Крок 2: Оцінюємо стан (temperature function)

**Як оцінити, наскільки добре рішення?**

```python
function calculate_energy(state):
    energy = 0
    
    # За кожне перекриття фігурок — плюс енергії
    for overlap in count_overlaps(state):
        energy += 100
    
    # За кожну фігурку поза полем — плюс енергії
    for outside in count_outside_field(state):
        energy += 50
    
    # За кожне вільне місце — плюс енергії
    for empty in count_empty_cells(state):
        energy += 10
    
    return energy  # менше енергії = краще рішення!
```

**Приклад:**
- Початковий стан: energy = 500 (погано!)
- Після покращення: energy = 200 (краще)
- Ідеальний стан: energy = 0 (без помилок!)

### Крок 3: Генеруємо сусідній стан (neighbor function)

**Що таке "сусідній стан"?** Це коли ми трохи змінюємо поточне рішення:

```python
function generate_neighbor(state):
    # Варіант 1: Змінити позицію однієї фігурки
    figure = random.choice([Фігурка 1, ..., Фігурка 8])
    new_position = random_valid_position()
    
    neighbor_state = state.copy()
    neighbor_state[figure] = new_position
    
    return neighbor_state

# АБО: Варіант 2: Міняємо місцями дві фігурки
function generate_neighbor(state):
    fig1, fig2 = random.sample([Фігурка 1, ..., Фігурка 8], 2)
    
    pos1 = state[fig1]
    pos2 = state[fig2]
    
    neighbor_state = state.copy()
    neighbor_state[fig1] = pos2
    neighbor_state[fig2] = pos1
    
    return neighbor_state
```

### Крок 4: Приймаємо рішення (acceptance function)

**Чи варто прийняти новий стан?**

```python
function should_accept(current_energy, new_energy, temperature):
    if new_energy < current_energy:
        # Краще — завжди приймаємо!
        return True
    
    # Гірше — приймаємо з певною ймовірністю
    probability = exp((current_energy - new_energy) / temperature)
    
    if random.random() < probability:
        return True  # Приймаємо, навіть якщо гірше!
    
    return False  # Відхиляємо
```

**Чому приймати гірші рішення?**
- 🎯 Щоб **не застрягти** у локальному мінімумі
- 💡 Як знайти кращий шлях через "погану" ділянку?

### Крок 5: Охолоджуємо (cooling schedule)

Поступово **знижуємо температуру**:

```python
temperature = initial_temperature  # Наприклад, 1000

for iteration in range(max_iterations):
    # ... пошук рішення ...
    
    # Охолодження
    temperature *= cooling_rate  # Наприклад, 0.95
    
    if temperature < min_temperature:
        break
```

**Графік охолодження:**
```
Початок:   T = 1000 (гаряче)
Крок 100:  T = 605
Крок 200:  T = 366
Крок 300:  T = 221
Крок 400:  T = 134
Крок 500:  T = 81
Кінець:    T = 0 (холодне!)
```

## 🎮 Алгоритм у дії (крок за кроком)

```python
class SimulatedAnnealing:
    def __init__(self):
        self.temperature = 1000.0
        self.initial_temperature = 1000.0
        self.min_temperature = 0.01
        self.cooling_rate = 0.95
    
    def solve(self, initial_state):
        current_state = initial_state
        current_energy = calculate_energy(current_state)
        
        best_state = current_state.copy()
        best_energy = current_energy
        
        while self.temperature > self.min_temperature:
            # Генеруємо сусідній стан
            neighbor_state = generate_neighbor(current_state)
            neighbor_energy = calculate_energy(neighbor_state)
            
            # Приймаємо або відхиляємо
            if self.should_accept(current_energy, neighbor_energy):
                current_state = neighbor_state
                current_energy = neighbor_energy
                
                # Оновлюємо найкраще рішення
                if current_energy < best_energy:
                    best_state = current_state.copy()
                    best_energy = current_energy
            
            # Перевіряємо, чи знайшли ідеальне рішення
            if best_energy == 0:
                return best_state
            
            # Охолоджуємо
            self.temperature *= self.cooling_rate
        
        return best_state
    
    def should_accept(self, current_energy, new_energy):
        if new_energy < current_energy:
            return True
        
        # Ймовірність прийняття гіршого рішення
        delta = current_energy - new_energy
        probability = exp(delta / self.temperature)
        
        return random.random() < probability
```

## 📊 Псевдокод повного алгоритму

```python
function simulated_annealing(initial_state):
    temperature = 1000.0
    
    current_state = initial_state
    current_energy = calculate_energy(current_state)
    
    best_state = current_state
    best_energy = current_energy
    
    while temperature > min_temperature:
        # Генеруємо сусідній стан
        neighbor_state = generate_neighbor(current_state)
        neighbor_energy = calculate_energy(neighbor_state)
        
        # Обчислюємо різницю енергій
        delta_E = neighbor_energy - current_energy
        
        # Приймаємо рішення
        if delta_E < 0:
            # Краще — завжди приймаємо
            current_state = neighbor_state
            current_energy = neighbor_energy
            
            if current_energy < best_energy:
                best_state = current_state.copy()
                best_energy = current_energy
        
        elif random() < exp(-delta_E / temperature):
            # Гірше — з ймовірністю приймаємо
            current_state = neighbor_state
            current_energy = neighbor_energy
            
            if current_energy < best_energy:
                best_state = current_state.copy()
                best_energy = current_energy
        
        # Охолоджуємо
        temperature *= cooling_rate
    
    return best_state, best_energy
```

## 🌡️ Параметри для налаштування

```python
initial_temperature = 1000.0   # Початкова температура
min_temperature = 0.01         # Кінцева температура
cooling_rate = 0.95            # Як швидко охолоджуємо?
max_iterations = 10000         # Скільки ітерацій максимум?
neighbor_function = "swap"     # Як генерувати сусідів?
```

## 📈 Чому це працює?

### Локальний мінімум vs Глобальний мінімум

```
Енергія
  ↑
  |    /\        ← локальний мінімум (погане рішення)
  |   /  \
  |  /    \____/
  | /            \      ← глобальний мінімум (найкраще!)
  |/              \___
  +------------------→ Стани

При звичайному пошуку: застрягнемо в локальному мінімумі!

При Simulated Annealing: 
- Гаряче — можемо "перестрибнути" через гірку
- Холодне — впорядковуємось у глобальний мінімум
```

## ✅ Плюси Simulated Annealing

| Плюс | Пояснення |
|------|-----------|
| **Не застрягає** | Може вийти з локальних мінімумів |
| **Простота** | Легко реалізувати |
| **Гнучкість** | Працює для різних задач |

## ❌ Мінуси Simulated Annealing

| Мінус | Пояснення |
|-------|-----------|
| **Не гарантовано** | Може не знайти оптимальне рішення |
| **Параметри** | Потрібно налаштувати температуру, охолодження тощо |
| **Час** | Може довго шукати для складних задач |

## 💡 Коли використовувати?

Simulated Annealing найкраще працює, коли:
- ✅ Пошук застрягає в локальних мінімумах
- ✅ Не потрібно ідеальне рішення (достатньо хорошого)
- ✅ Можна витратити час на пошук

## 🎯 Висновок

**Simulated Annealing** — це як охолодження металу для знаходження найкращої структури! 

Це потужний метод, який допомагає уникнути застрягання в локальних мінімумах завдяки можливості тимчасово прийняти гірші рішення.
