# OptiCourier – Priority-Aware Courier Route Optimization

## Overview

OptiCourier is a C++-based courier and delivery route optimization system designed to handle multiple deliveries with different priority levels.

In a real delivery business, minimizing the total travel distance is not always the only objective. Some customers may pay for premium or priority delivery services, requiring their packages to be handled before standard deliveries.

OptiCourier addresses this requirement by combining **priority-based delivery scheduling** with **graph-based shortest path algorithms**.

The system prioritizes important deliveries while still using efficient routes. When multiple shortest paths are available for a destination, it evaluates the deliveries that can be completed along each path and selects the route that provides greater delivery value.

---

## Problem Statement

Traditional route optimization focuses primarily on finding the shortest possible route. However, a courier company may have additional business requirements.

For example:

- Some customers may pay extra for high-priority delivery.
- High-priority deliveries may need to be completed before standard deliveries.
- Multiple deliveries may lie along the same route.
- When two routes have the same travel cost, one route may allow the courier to complete more valuable deliveries than the other.

Therefore, the problem is not simply:

> "How can we find the globally shortest route?"

Instead, the problem addressed by OptiCourier is:

> **How can a courier service prioritize important deliveries while using shortest-path routing and opportunistically completing additional deliveries along the selected route?**

---

## Solution Approach

OptiCourier uses a **priority-aware routing heuristic**.

The system follows these main steps:

1. Read the road network from `map.txt`.
2. Read delivery destinations and their priority levels from `delivery.txt`.
3. Sort pending deliveries according to priority.
4. Select the highest-priority pending delivery.
5. Use Dijkstra's Algorithm to find the shortest path or all equal-cost shortest paths to that destination.
6. If multiple shortest paths exist, evaluate the pending deliveries encountered along each path.
7. Select the path with the highest delivery score.
8. Mark all deliveries encountered on the selected path as completed.
9. Continue the process for the remaining deliveries.
10. Display the final route, total route weight, and delivery summary.

This approach ensures that priority commitments are respected while avoiding unnecessary travel when additional deliveries can be completed on the same route.

---

## Why Priority-Based Routing?

In a real courier company, every delivery may not have the same business value.

For example, a customer may pay an additional amount for:

- Express delivery
- Same-day delivery
- Premium delivery
- High-priority handling

Because of this, a company may intentionally choose to serve high-priority customers before optimizing the overall route for every package.

OptiCourier models this idea using delivery priorities:

| Priority | Priority Value |
|----------|---------------:|
| High     | 3 |
| Medium   | 2 |
| Low      | 1 |
| Normal   | 0 |

The current system follows a **priority-first strategy**:

```text
High → Medium → Low → Normal
