# Function to implement the merge sort
def mergeSort(arr):
    if len(arr)>1:
        mid = len(arr)//2
        right_half = arr[:mid]
        left_half = arr[mid:]

        # take the recursion on both half
        mergeSort(left_half)
        mergeSort(right_half)

        i = j = k = 0
        # merge the sorted half
        while i<len(left_half) and j<len(right_half):
            # Compare the delivery time
            if left_half[i][1]<right_half[j][1]:
                arr[k] = left_half[i]
                i += 1
            else:
                arr[k] = right_half[j]
                j += 1
            k += 1

        # check for remaining element of left_half
        while i<len(left_half):
            arr[k] = left_half[i]
            i += 1
            k += 1

        # check for remaining element of right_half
        while j<len(right_half):
            arr[k] = right_half[j]
            j += 1
            k += 1

# function for printting the orders
def printorder(orders):
    for order in orders:
        print(f"The Order ID : {order[0]}, Delivery Time : {order[1]}")

# Example orders(order_id,delivery_time)
orders = [
    (101,25),
    (102,5),
    (103,20),
    (104,10),
    (105,15)
]

# functional call
mergeSort(orders)

print("The orders are sorted according to delivery time : ")
printorder(orders)
