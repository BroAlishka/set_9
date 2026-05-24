# A1. Сортировка строк

В этой папке лежит практическая часть по сравнению обычных и адаптированных алгоритмов сортировки строк.

## Файлы

- `A1_experiment.cpp` - запуск экспериментов.
- `StringAlgorithms.hpp` - классы генератора, тестера и реализации сортировок.
- `plot_results.py` - построение графиков.
- `results.csv` - полные результаты измерений.
- `quick_results.csv` - краткая таблица для размера `n = 3000`.
- `graphs/` - графики времени и количества посимвольных сравнений.
- `A1_report.tex` - отчет в LaTeX.
- `A1_report.pdf` - PDF-версия отчета.

Файлы для отправки в Codeforces лежат в `../codeforces/`:

- `A1m.cpp` - String MergeSort;
- `A1q.cpp` - String QuickSort;
- `A1r.cpp` - MSD Radix Sort;
- `A1rq.cpp` - MSD Radix Sort с переключением на String QuickSort.

## Запуск из корня репозитория

```bash
make
make experiment
make plots
```

После этого обновятся `solutions/A1/results.csv` и графики в `solutions/A1/graphs/`.
