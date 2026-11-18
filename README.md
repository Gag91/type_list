# C++20 Type List

**A simple C++20 type_list whit bunch of features**

## Features

## Element Access
- `front`
- `back`
- `at<N>`

## Size & State
- `size`
- `empty`
- `clear`
- `to_tuple`

## Membership
- `contains<T>`
- `indexOf<T>`
- `count<T>`
- `count_if<Pred>`

## Adding Elements
- `push_back<Us...>`
- `push_front<Us...>`
- `append<T>`
- `append_list<U>`

## Removing Elements
- `pop_front`
- `pop_back`
- `erase<U>`

## Slicing & Sorting
- `slice<Start, End>`
- `sort`

## Filtering
- `filter<Predicate>`
- `hp::not_same_as<U>`

## Algorithm-Style Operations
- `all_of<Predicate>()`
- `any_of<Predicate>()`
- `for_each<T, Predicate>(func)`

## Helper
- `hp::replace<N, T, List>`
- `hp::repeat<T, N>`
- `hp::concat<ListA, ListB>`
- `hp::slice<Start, End, List>`
- `hp::is_type_list<T>`
- `hp::is_type_list_v<T>`

# Build
## Using [HelpMake](https://gag91.github.io/HelpMake/install)
```bash
hm -b --debug
```
## Manually
```bash
g++ -std=c++20 src/type_list.cpp -o type_list.exe
```

## Requirements
- C++20 Compiler

## Tests
| Section | Count |
| :--- | :---: |
| Size / empty | 4 |
| front / back | 4 |
| `at<N>` | 4 |
| `push_back` / `push_front` | 4 |
| `pop_front` / `pop_back` | 6 |
| `clear` | 1 |
| `concat` | 4 |
| `filter` | 6 |
| `erase` | 5 |
| `contains` | 4 |
| `count` | 3 |
| `count_if` | 6 |
| `all_of` | 4 |
| `any_of` | 4 |
| `indexOf` | 3 |
| `slice` | 5 |
| `to_tuple` | 2 |
| `sort` | 4 |
| `sort` | 5 |
| `repeat` | 5 |
| `replace` | 4 |
| **Total** | **59** |
