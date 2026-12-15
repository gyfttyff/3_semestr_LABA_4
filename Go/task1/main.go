package main

import (
	"fmt"
	"math/rand"
	"runtime"
	"sync"
	"sync/atomic"
	"time"
)

// ЗАМКИ 

// NoLock — для демонстрации гонки
type NoLock struct{}

func (l *NoLock) Lock()   {}
func (l *NoLock) Unlock() {}

// MutexLock
type MutexLock struct {
	m sync.Mutex
}

func (l *MutexLock) Lock()   { l.m.Lock() }
func (l *MutexLock) Unlock() { l.m.Unlock() }

// SemaphoreLock — работает как мьютекс (счётчик = 1)
type SemaphoreLock struct {
	ch chan struct{}
}

func NewSemaphoreLock() *SemaphoreLock {
	return &SemaphoreLock{ch: make(chan struct{}, 1)}
}

func (l *SemaphoreLock) Lock()   { l.ch <- struct{}{} }
func (l *SemaphoreLock) Unlock() { <-l.ch }

// SpinLock — крутится в цикле
type SpinLock struct {
	flag int32
}

func (l *SpinLock) Lock() {
	for atomic.CompareAndSwapInt32(&l.flag, 0, 1) == false {
		// просто крутимся
	}
}

func (l *SpinLock) Unlock() {
	atomic.StoreInt32(&l.flag, 0)
}

// SpinWaitLock — крутится, но уступает процессор
type SpinWaitLock struct {
	flag int32
}

func (l *SpinWaitLock) Lock() {
	for atomic.CompareAndSwapInt32(&l.flag, 0, 1) == false {
		runtime.Gosched() // уступаем процессор
	}
}

func (l *SpinWaitLock) Unlock() {
	atomic.StoreInt32(&l.flag, 0)
}

// MonitorLock — мьютекс + ожидание условия
type MonitorLock struct {
	mu       sync.Mutex
	cond     *sync.Cond
	occupied bool
}

func NewMonitorLock() *MonitorLock {
	m := &MonitorLock{}
	m.cond = sync.NewCond(&m.mu)
	return m
}

func (l *MonitorLock) Lock() {
	l.mu.Lock()
	for l.occupied {
		l.cond.Wait()
	}
	l.occupied = true
	l.mu.Unlock()
}

func (l *MonitorLock) Unlock() {
	l.mu.Lock()
	l.occupied = false
	l.cond.Signal()
	l.mu.Unlock()
}

// MyBarrier — барьер на N горутин
type MyBarrier struct {
	n     int
	count int
	mu    sync.Mutex
	gate  chan struct{}
}

func NewMyBarrier(n int) *MyBarrier {
	return &MyBarrier{n: n, gate: make(chan struct{})}
}

func (b *MyBarrier) Sync() {
	b.mu.Lock()
	b.count++
	if b.count == b.n {
		close(b.gate)
	}
	b.mu.Unlock()
	<-b.gate
}

// СЕКУНДОМЕР

type Stopwatch struct {
	start time.Time
	end   time.Time
}

func (s *Stopwatch) Start() { s.start = time.Now() }
func (s *Stopwatch) Stop()  { s.end = time.Now() }

func (s *Stopwatch) ElapsedMilliseconds() float64 {
	return float64(s.end.Sub(s.start).Microseconds()) / 1000.0
}

// БЕНЧМАРК 

type BenchmarkResult struct {
	Name       string
	MeanMs     float64
	MinMs      float64
	MaxMs      float64
	Iterations int
}

type Benchmark struct {
	warmupCount int
	runCount    int
}

func NewBenchmark(warmup, runs int) *Benchmark {
	return &Benchmark{warmupCount: warmup, runCount: runs}
}

func (b *Benchmark) Run(name string, fn func() float64) BenchmarkResult {
	// Разогрев
	for i := 0; i < b.warmupCount; i++ {
		fn()
	}

	// Основные замеры
	times := make([]float64, b.runCount)
	for i := 0; i < b.runCount; i++ {
		times[i] = fn()
	}

	// Считаем статистику
	sum, minVal, maxVal := 0.0, times[0], times[0]
	for _, t := range times {
		sum += t
		if t < minVal {
			minVal = t
		}
		if t > maxVal {
			maxVal = t
		}
	}

	return BenchmarkResult{
		Name:       name,
		MeanMs:     sum / float64(b.runCount),
		MinMs:      minVal,
		MaxMs:      maxVal,
		Iterations: b.runCount,
	}
}

func PrintResult(r BenchmarkResult) {
	fmt.Printf("%s: среднее=%.4f мс, мин=%.3f, макс=%.3f (прогонов: %d)\n",
		r.Name, r.MeanMs, r.MinMs, r.MaxMs, r.Iterations)
}

// ТЕСТ ЗАМКА 

// workerFunc — функция, которую выполняет каждая горутина
func workerFunc(sharedText *[]byte, lock interface {
	Lock()
	Unlock()
}, iterations, seed int) {
	rng := rand.New(rand.NewSource(int64(seed)))
	for j := 0; j < iterations; j++ {
		c := byte(33 + rng.Intn(94)) // 33..126
		lock.Lock()
		*sharedText = append(*sharedText, c)
		lock.Unlock()
	}
}

// runLockTest — запускает N горутин, каждая пишет M случайных символов в общую строку
// Возвращает время выполнения в мс
func runLockTest(threads, iterations int, lock interface {
	Lock()
	Unlock()
}) float64 {
	sharedText := make([]byte, 0, threads*iterations)
	var wg sync.WaitGroup
	wg.Add(threads)

	for i := 0; i < threads; i++ {
		go func(seed int) {
			defer wg.Done()
			workerFunc(&sharedText, lock, iterations, seed)
		}(i + 1)
	}

	sw := &Stopwatch{}
	sw.Start()
	wg.Wait()
	sw.Stop()

	expected := threads * iterations
	if len(sharedText) != expected {
		fmt.Printf("  Гонка! Ожидалось %d символов, получено %d\n", expected, len(sharedText))
	}

	elapsed := sw.ElapsedMilliseconds()
	if elapsed < 0 {
		elapsed = 0
	}
	return elapsed
}

// barrierWorkerFunc — функция для потока с барьером (БЕЗ замка)
func barrierWorkerFunc(sharedText *[]byte, barrier *MyBarrier, iterations, seed int) {
	rng := rand.New(rand.NewSource(int64(seed)))
	barrier.Sync() // Все горутины стартуют одновременно

	for j := 0; j < iterations; j++ {
		c := byte(33 + rng.Intn(94))
		// нет замка, пишем напрямую в общую строку
		*sharedText = append(*sharedText, c)
	}
}

// runBarrierTest — тест барьера
func runBarrierTest(threads, iterations int) float64 {
	sharedText := make([]byte, 0, threads*iterations)
	barrier := NewMyBarrier(threads)
	var wg sync.WaitGroup
	wg.Add(threads)

	for i := 0; i < threads; i++ {
		go func(seed int) {
			defer wg.Done()
			barrierWorkerFunc(&sharedText, barrier, iterations, seed)
		}(i + 1)
	}

	sw := &Stopwatch{}
	sw.Start()
	wg.Wait()
	sw.Stop()

	expected := threads * iterations
	if len(sharedText) != expected {
		fmt.Printf("  Гонка! Барьер не защитил данные. Ожидалось %d символов, получено %d\n", expected, len(sharedText))
	}

	elapsed := sw.ElapsedMilliseconds()
	if elapsed < 0 {
		elapsed = 0
	}
	return elapsed
}

func main() {
	threads := 4
	iterations := 50000

	fmt.Println("Задание 1: Гонка символов (Go)")
	fmt.Printf("Потоков: %d, итераций: %d\n\n", threads, iterations)

	bench := NewBenchmark(3, 10)

	fmt.Println("Результаты")
	PrintResult(bench.Run("NoLock", func() float64 {
		return runLockTest(threads, iterations, &NoLock{})
	}))
	PrintResult(bench.Run("Mutex", func() float64 {
		return runLockTest(threads, iterations, &MutexLock{})
	}))
	PrintResult(bench.Run("Semaphore", func() float64 {
		return runLockTest(threads, iterations, NewSemaphoreLock())
	}))
	PrintResult(bench.Run("SpinLock", func() float64 {
		return runLockTest(threads, iterations, &SpinLock{})
	}))
	PrintResult(bench.Run("SpinWait", func() float64 {
		return runLockTest(threads, iterations, &SpinWaitLock{})
	}))
	PrintResult(bench.Run("Monitor", func() float64 {
		return runLockTest(threads, iterations, NewMonitorLock())
	}))
	PrintResult(bench.Run("Barrier", func() float64 {
		return runBarrierTest(threads, iterations)
	}))

	fmt.Println("\nАнализ")
	fmt.Println("1. NoLock: гонка данных (строка портится, длина неверная).")
	fmt.Println("2. Mutex/Semaphore: стандартная защита, поток засыпает при ожидании.")
	fmt.Println("3. SpinLock/SpinWait: поток крутится в цикле, быстрее на коротких операциях.")
	fmt.Println("4. Monitor: мьютекс + ожидание условия (звонок).")
	fmt.Println("5. Barrier: синхронизирует старт потоков, но НЕ защищает данные.")
}