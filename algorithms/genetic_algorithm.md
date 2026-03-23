# Алгоритм 4: Genetic Algorithm (Генетичний алгоритм)

## 🎯 Що це таке?

Уявіть, що ви маєте **багато-багато** варіантів розстановки фігурок. Ви обираєте найкращі, "мішуєте" їх між собою, додаєте трохи випадковості — і так поступово покращуєте рішення! Це як **еволюція**, тільки для пазлів!

## 📖 Пояснення для дітей

### Уявіть гру з тваринами

У лісі живуть тварини:
- 🐯 Сильні та швидкі
- 🦒 Довгі шиї
- 🐢 Повільні

**Що відбувається?**
1. Тварини народжують дитинчат
2. Дитинчата трохи схожі на батьків (спадковість)
3. Але є маленькі зміни (мутації)
4. Сильніші виживають і дають більше потомства

**Через багато поколінь** — всі тварини стають сильними!

### Або як вирощування квітів

Уявіть, що ви садівник:
1. 🌱 Посаджуєте багато насіння
2. 💧 Поливаєте та доглядаєте
3. ✂️ Відрізаєте слабкі квіти (залишаєте сильні)
4. 🌸 Сієте з найкращих квіток
5. Повторюєте кроки 2-4

**Через багато циклів** — у вас найкрасивіші квіти!

## 🔧 Як це працює для нашого пазлу?

### Крок 1: Створюємо "популяцію"

Уявіть, що у нас є **100 варіантів** розстановки фігурок (випадкових):

```
Покоління 0:
Варіант 1: [фіг.1 на [3,3], фіг.2 на [0,5], ...]  ← багато помилок
Варіант 2: [фіг.1 на [0,0], фіг.2 на [2,2], ...]  ← менше помилок
Варіант 3: [фіг.1 на [1,1], фіг.2 на [4,4], ...]  ← багато помилок
...
```

### Крок 2: Оцінюємо кожне рішення (fitness function)

**Як оцінити, наскільки добре рішення?**

```python
function calculate_fitness(рішення):
    score = 0
    
    # За кожну перекриття фігурок — мінус 10 балів
    for each_overlap:
        score -= 10
    
    # За кожну фігурку поза полем — мінус 5 балів
    for each_outside:
        score -= 5
    
    # За кожне вільне місце (яке не заповнене) — мінус 2 бали
    for each_empty_cell:
        score -= 2
    
    return score
```

**Приклад оцінки:**
- Варіант 1: -50 балів (багато помилок)
- Варіант 2: -15 балів (краще!)
- Варіант 3: -30 балів (середньо)

### Крок 3: Обираємо найкращих (selection)

Ми обираємо **найкращі варіанти**, щоб вони стали "батьками" для наступного покоління:

```
Покоління 1:
Варіант 2: -15 балів  ← обрано як батько!
Варіант 4: -18 балів  ← обрано як мати!
Варіант 7: -20 балів  ← обрано як батько!
...
```

**Як обираємо?** Чим краще рішення — тим більша ймовірність бути обраним.

### Крок 4: Мішуємо варіанти (crossover)

Беремо двох "батьків" і створюємо "дитину":

```
Батько:  [A, B, C, D, E, F, G, H]
Мати:    [a, b, c, d, e, f, g, h]
                    ↓
Дитина: [A, b, C, d, E, f, g, H]  ← змішали частини батька та матері!
```

**Або по-іншому:**
```
Батько:  ████████ (фігурки 1-4 від батька)
Мати:    ████████ (фігурки 5-8 від матері)
                    ↓
Дитина: [A, B, C, D, e, f, g, h]  ← гібрид!
```

### Крок 5: Додаємо випадкові зміни (mutation)

З невеликою ймовірністю (наприклад, 10%) ми **випадково змінюємо** позицію фігурки:

```
Дитина: [A на [3,3], B на [2,2], C на [1,1], ...]
                    ↓
Мутація: [A на [5,5], B на [2,2], C на [1,1], ...]  ← A змінили позицію!
```

### Крок 6: Повторюємо

Створюємо нове покоління з дітей і повторюємо кроки 2-5 багато разів!

## 🎮 Алгоритм у дії (крок за кроком)

```python
# Початок еволюції
популяція = generate_random_population(size=100)

for покоління in range(100):
    # Оцінюємо кожне рішення
    for індивід in популяція:
        індивід.fitness = calculate_fitness(індивід)
    
    # Обираємо найкращих
    батьки = select_parents(популяція, count=50)
    
    # Створюємо нове покоління
    нові_діти = []
    for i in range(100):
        parent1 = random.choice(батьки)
        parent2 = random.choice(батьки)
        
        дитина = crossover(parent1, parent2)
        
        if random.random() < 0.1:  # 10% ймовірність мутації
            дитина = mutate(дитина)
        
        нові_діти.append(дитина)
    
    популяція = нові_діти
    
    # Перевіряємо, чи знайшли рішення
    if best_fitness(популяція) == 0:
        print("Розв'язок знайдено!")
        break
```

## 📊 Псевдокод повного алгоритму

```python
class GeneticAlgorithm:
    def __init__(self, population_size=100):
        self.population_size = population_size
    
    def solve(self):
        # Створюємо початкову популяцію
        population = [random_solution() for _ in range(self.population_size)]
        
        best_solution = None
        best_fitness = -infinity
        
        for generation in range(max_generations):
            # Оцінюємо кожне рішення
            for individual in population:
                individual.fitness = self.calculate_fitness(individual)
                
                if individual.fitness > best_fitness:
                    best_fitness = individual.fitness
                    best_solution = individual
            
            # Перевіряємо, чи знайшли ідеальне рішення (fitness = 0)
            if best_fitness == 0:
                return best_solution
            
            # Створюємо нове покоління
            population = self.evolve(population)
        
        return best_solution
    
    def evolve(self, population):
        parents = self.select_parents(population)
        new_population = []
        
        while len(new_population) < self.population_size:
            parent1 = random.choice(parents)
            parent2 = random.choice(parents)
            
            child = self.crossover(parent1, parent2)
            
            if random.random() < mutation_rate:
                child = self.mutate(child)
            
            new_population.append(child)
        
        return new_population
    
    def calculate_fitness(self, solution):
        score = 0
        
        # Штрафи за перекриття фігурок
        for overlap in count_overlaps(solution):
            score -= 100
        
        # Штрафи за вихід за межі поля
        for outside in count_outside_field(solution):
            score -= 50
        
        # Штрафи за незаповнені клітинки
        for empty in count_empty_cells(solution):
            score -= 10
        
        # Бонуси за правильне розміщення дати та місяця
        if correct_date_month_placement(solution):
            score += 200
        
        return -score  # повертаємо від'ємне значення (менше помилок = краще)
    
    def select_parents(self, population):
        # Tournament selection: обираємо кілька випадкових і беремо найкращого
        parents = []
        for _ in range(len(population)):
            competitors = random.sample(population, k=5)
            winner = max(competitors, key=lambda x: x.fitness)
            parents.append(winner)
        return parents
    
    def crossover(self, parent1, parent2):
        # Single-point crossover
        cut_point = random.randint(0, 8)  # 8 фігурок
        
        child = []
        for i in range(8):
            if i < cut_point:
                child.append(parent1[i])
            else:
                child.append(parent2[i])
        
        return Solution(child)
    
    def mutate(self, solution):
        # Змінюємо позицію випадкової фігурки на випадкову
        figure_index = random.randint(0, 7)
        new_position = random_valid_position()
        
        solution[figure_index] = new_position
        return solution
```

## ✅ Плюси генетичного алгоритму

| Плюс | Пояснення |
|------|-----------|
| **Паралельний пошук** | Одночасно шукає в багатьох місцях |
| **Не застрягає** | Може "перестрибнути" локальні мінімуми |
| **Гнучкість** | Легко адаптувати під різні задачі |

## ❌ Мінуси генетичного алгоритму

| Мінус | Пояснення |
|-------|-----------|
| **Не гарантовано** | Може не знайти рішення, навіть якщо воно існує |
| **Повільний** | Потрібно багато поколінь для покращення |
| **Налаштування** | Потрібно підібрати параметри (розмір популяції, мутація тощо) |

## 💡 Параметри для налаштування

```python
population_size = 100      # Скільки варіантів одночасно?
mutation_rate = 0.1        # З якою ймовірністю міняти?
crossover_rate = 0.8       # З якою ймовірністю мішати батьків?
selection_method = "tournament"  # Як обирати батьків?
max_generations = 1000     # Скільки поколінь шукати?
```

## 🎯 Висновок

**Генетичний алгоритм** — це як еволюція природи, тільки для пазлів! 

Це потужний метод, особливо коли інші алгоритми зазнають невдачі. Він не гарантує знайти рішення, але часто знаходить **добре наближене**!
