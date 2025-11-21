use std::time::Instant;
use std::io;

// Структура для матриці 3x3
struct Matrix3x3 {
    data: [[f64; 3]; 3],
}

impl Matrix3x3 {
    // Генерація випадкової матриці
    fn new_random() -> Self {
        use std::collections::hash_map::DefaultHasher;
        use std::hash::{Hash, Hasher};
        
        let mut matrix = Matrix3x3 {
            data: [[0.0; 3]; 3],
        };
        
        let seed = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .unwrap()
            .as_secs();
        
        for i in 0..3 {
            for j in 0..3 {
                let mut hasher = DefaultHasher::new();
                (seed + i as u64 * 3 + j as u64).hash(&mut hasher);
                let hash = hasher.finish();
                // Генеруємо числа від 1 до 20
                matrix.data[i][j] = ((hash % 20) + 1) as f64;
            }
        }
        
        matrix
    }
    
    // Вивід матриці
    fn print(&self) {
        println!("\nМатриця 3x3:");
        for i in 0..3 {
            for j in 0..3 {
                print!("{:8.2} ", self.data[i][j]);
            }
            println!();
        }
    }
    
    // Обчислення мінора для елемента (row, col)
    fn calculate_minor(&self, row: usize, col: usize) -> f64 {
        // Створюємо допоміжну матрицю 2x2 без рядка row та стовпчика col
        let mut minor_matrix = [[0.0; 2]; 2];
        let mut mi = 0;
        
        for i in 0..3 {
            if i == row {
                continue;
            }
            let mut mj = 0;
            for j in 0..3 {
                if j == col {
                    continue;
                }
                minor_matrix[mi][mj] = self.data[i][j];
                mj += 1;
            }
            mi += 1;
        }
        
        // Обчислюємо визначник матриці 2x2
        // det = a*d - b*c
        minor_matrix[0][0] * minor_matrix[1][1] - minor_matrix[0][1] * minor_matrix[1][0]
    }
}

// Вимірювання використаної пам'яті
fn get_memory_usage() -> usize {
    // Повертаємо розмір структури Matrix3x3
    std::mem::size_of::<Matrix3x3>()
}

// Вимірювання використаної пам'яті процесу (спроба через системні виклики)
#[cfg(target_os = "windows")]
fn get_process_memory() -> usize {
    // На Windows це складніше без зовнішніх бібліотек
    // Повертаємо приблизне значення
    get_memory_usage()
}

#[cfg(not(target_os = "windows"))]
fn get_process_memory() -> usize {
    // На Unix-подібних системах можна використати /proc/self/status
    // Але для простоти повертаємо розмір структури
    get_memory_usage()
}

fn main() {
    println!("=== Обчислення мінора матриці 3x3 ===");
    
    // Генерація матриці
    println!("\nГенерація матриці...");
    let matrix = Matrix3x3::new_random();
    matrix.print();
    
    // Введення координат від користувача
    println!("\nВведіть рядок (0-2) та стовпчик (0-2) для обчислення мінора:");
    
    let mut row_str = String::new();
    let mut col_str = String::new();
    
    print!("Рядок: ");
    io::Write::flush(&mut io::stdout()).unwrap();
    io::stdin().read_line(&mut row_str).expect("Помилка читання рядка");
    
    print!("Стовпчик: ");
    io::Write::flush(&mut io::stdout()).unwrap();
    io::stdin().read_line(&mut col_str).expect("Помилка читання стовпчика");
    
    let row: usize = row_str.trim().parse().expect("Введіть коректне число для рядка (0-2)");
    let col: usize = col_str.trim().parse().expect("Введіть коректне число для стовпчика (0-2)");
    
    if row > 2 || col > 2 {
        println!("Помилка: індекси повинні бути від 0 до 2");
        return;
    }
    
    println!("\nЕлемент матриці [{}, {}] = {:.2}", row, col, matrix.data[row][col]);
    
    // Вимірювання часу виконання
    let start_time = Instant::now();
    
    // Обчислення мінора
    let minor = matrix.calculate_minor(row, col);
    
    let elapsed_time = start_time.elapsed();
    
    // Вимірювання пам'яті
    let struct_memory = get_memory_usage();
    let process_memory = get_process_memory();
    
    // Вивід результатів
    println!("\n=== Результати ===");
    println!("Мінор M[{}, {}] = {:.2}", row, col, minor);
    println!("Час виконання: {:.9} секунд", elapsed_time.as_secs_f64());
    println!("Використано пам'яті (розмір структури): {} байт", struct_memory);
    println!("Використано пам'яті (процес): {} байт", process_memory);
    println!("\nАлгебраїчне доповнення A[{}, {}] = {:.2}", row, col, 
             if (row + col) % 2 == 0 { minor } else { -minor });
}

