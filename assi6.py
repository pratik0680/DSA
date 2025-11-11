def fractionalKnapsack(capacity, weights, profits):
    # Calculate profits per weights for each parcel
    ratio = [(profits[i]/weights[i], weights[i],profits[i]) for i in range(len(weights))]

    # Sort the ratio in decending order
    ratio.sort(key=lambda x:x[0], reverse=True)

    total_profit = 0.0
    remaining_capacity = capacity

    for r,w,p in ratio:
        if remaining_capacity == 0:
            break

        # Take the full parcel if it's fit
        if w <= remaining_capacity:
            total_profit += p
            remaining_capacity -= w
        else:
            # Take the fraction of parcel to full the reamining capacity of truck
            fraction = remaining_capacity / w
            total_profit += p*fraction
            remaining_capacity = 0

    return total_profit

# Example usage
capacity = 60
weights = [10,40,20,30]
profits = [60,40,100,120]

max_profit = fractionalKnapsack(capacity, weights, profits)
print(f"Maximum profit to shipping partial orders : {max_profit}")

