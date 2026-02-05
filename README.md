# TripAnalyzer – City RideShare Trip Analysis (C++)

## 📌 Project Overview

**TripAnalyzer** is a C++ application developed for the **Bahcesehir University CMP2003 Data Structures & Algorithms Course Project** 
The purpose of the project is to efficiently analyze large-scale ride-share CSV data and identify:

- The **Top-K busiest pickup zones**
- The **Top-K busiest pickup zone + hour combinations**

The project focuses on **correctness, algorithmic efficiency, and performance**, especially under large input sizes.

---

## 🧠 Design & Implementation Overview

The application processes CSV input **line by line** and aggregates trip information using efficient data structures.  
At the core of the design is the following structure:

```cpp
unordered_map<string, int[25]>
```

- The key (`string`) represents the **PickupZoneID**
- The value (`int[25]`) stores:
  - Indices `0–23`: hourly trip counts
  - Index `24`: total trip count for the zone

The use of `unordered_map` is intentional, as it provides **average O(1)** time complexity for insertion and lookup operations through hashing.

---

## ⚡ Input / Output Performance

Since the project processes large CSV files, I/O performance is a critical concern.  
To reduce unnecessary overhead, the following optimizations are applied:

```cpp
std::ios::sync_with_stdio(false);
std::cin.tie(nullptr);
```

These settings:
- Disable synchronization with C-style I/O
- Prevent automatic flushing of output streams
- Improve performance when reading large files

The program’s logic and output remain unchanged; only unnecessary I/O overhead is removed.

---

## 🧩 CSV Parsing Strategy

Each CSV line is validated and parsed carefully:

- Lines with missing columns are discarded
- `PickupZoneID` is extracted using comma positions
- Empty or malformed zone fields are safely ignored

This ensures robustness against dirty or malformed input data.

---

## 🕒 Hour Parsing (PickupDateTime)

The hour value (0–23) is extracted from the `PickupDateTime` field using a custom, character-level parsing method.

Key characteristics of this approach:
- Avoids expensive string operations (`stoi`, `substr`, `stringstream`)
- Works in a single pass over the relevant substring
- Validates both format and value range
- Safely skips invalid timestamps

This method is well-suited for large-scale data processing.

---

## 📊 Data Aggregation & Transformation

After all input lines are processed:
- Aggregated data is transferred into `vector` structures
- Only entries with non-zero counts are included
- Custom structs are used to represent zone and slot summaries

This transformation enables efficient sorting and result extraction.

---

## 🔝 Top-K Selection & Sorting

To identify the most frequent zones and time slots, the project uses:

```cpp
std::partial_sort
```

This approach:
- Sorts only the top K elements
- Runs in **O(N log K)** time
- Avoids the overhead of full sorting (**O(N log N)**)

---

## 🔁 Tie-Breaking Strategy

When multiple entries have the same trip count, results are ordered deterministically using:
1. Trip count (descending)
2. PickupZoneID (alphabetical order)
3. Hour value (ascending, for slot results)

This guarantees consistent output across executions.

---

## 🧮 Complexity Summary

| Operation | Average Time Complexity |
|---------|------------------------|
| Insert / Update | O(1) |
| Search | O(1) |
| Top-K Selection | O(N log K) |

---

## ▶️ Build & Run (VS Code)

```bash
g++ -std=c++17 main.cpp analyzer.cpp -o TripAnalyzer
./TripAnalyzer data/SmallTrips.csv
```

---

## 🎓 Academic Context

This repository represents the final version of a **Bahcesehir University CMP2003 Data Structures & Algorithms Course Project**.  

---

## ✅ Notes

This project demonstrates the practical application of data structures and algorithms to a real-world-style data analysis problem, with an emphasis on performance and scalability.
