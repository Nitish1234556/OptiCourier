# 🚚 OptiCourier – Smart Courier & Delivery Optimization

**One-line description:**
An intelligent courier and delivery management system powered by C++ and graph algorithms to find the most efficient delivery routes.

---

## ✨ Features

* 📦 **Courier Management** – Handle multiple deliveries with ease.
* 🗺️ **Optimized Routing** – Uses **Dijkstra’s Algorithm** for shortest path calculation.
* 🧩 **Modular Code** – Clean separation of logic across multiple files (`graph.cpp`, `delivery.cpp`, etc.).
* 📂 **File-Based Input** – Reads delivery and map data from text files for flexibility.
* ⚡ **Fast & Efficient** – Optimized for performance in large delivery networks.

---

## 📂 Project Structure

```
OptiCourier-main/
│── main.cpp         # Entry point of the program
│── delivery.cpp     # Courier and delivery logic
│── dijkstra.cpp     # Dijkstra’s algorithm implementation
│── graph.cpp        # Graph representation and operations
│── headers.h        # Header file with declarations
│── delivery.txt     # Sample delivery data
│── map.txt          # Sample map/graph data
```

---

## 🚀 Getting Started

### 🔧 Compile and Run

1. Open terminal/command prompt in the project directory.
2. Compile the program:

   ```bash
   g++ main.cpp delivery.cpp dijkstra.cpp graph.cpp -o OptiCourier
   ```
3. Run it:

   ```bash
   ./OptiCourier
   ```

### 📝 Input Files

* **`map.txt`** → Defines the graph/network of routes.
* **`delivery.txt`** → Contains courier/delivery details.

You can edit these files to test different delivery networks.

---

## 📸 Example Workflow

1. Define cities/locations and routes in `map.txt`.
2. Add delivery requests in `delivery.txt`.
3. Run the program – OptiCourier will compute the shortest and most efficient delivery paths.

---


This project is for educational and demonstration purposes.

---

🚀 **OptiCourier – Deliver Smarter, Faster, Better!**
