
import matplotlib.pyplot as plt
import os

# Results from our benchmark runs
strategies = ["First Fit", "Best Fit"]

execution_time = [2, 12]
internal_fragmentation = [80, 16]
external_fragmentation = [0.71, 2.11]

os.makedirs("results", exist_ok=True)

# Graph 1: Execution time
plt.figure(figsize=(8, 5))
plt.bar(strategies, execution_time)
plt.title("Execution Time: First Fit vs Best Fit")
plt.ylabel("Execution Time (ms)")
plt.xlabel("Allocation Strategy")
plt.savefig("results/execution_time.png", dpi=300)
plt.show()

# Graph 2: Internal fragmentation
plt.figure(figsize=(8, 5))
plt.bar(strategies, internal_fragmentation)
plt.title("Internal Fragmentation Comparison")
plt.ylabel("Wasted Memory (bytes)")
plt.xlabel("Allocation Strategy")
plt.savefig("results/internal_fragmentation.png", dpi=300)
plt.show()

# Graph 3: External fragmentation
plt.figure(figsize=(8, 5))
plt.bar(strategies, external_fragmentation)
plt.title("External Fragmentation Comparison")
plt.ylabel("External Fragmentation (%)")
plt.xlabel("Allocation Strategy")
plt.savefig("results/external_fragmentation.png", dpi=300)
plt.show()

print("All graphs saved inside the results folder.")
