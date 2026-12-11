
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct Node {
    int id;
    struct Node *left;
    struct Node *right;
} Node;

Product inventory[MAX];
int count = 0;

Node *root = NULL;

// ---------- BST FUNCTIONS ----------

Node* insertBST(Node *root, int id) {
    if (root == NULL) {
        Node *newNode = malloc(sizeof(Node));
        newNode->id = id;
        newNode->left = newNode->right = NULL;
        return newNode;
    }

    if (id < root->id)
        root->left = insertBST(root->left, id);
    else if (id > root->id)
        root->right = insertBST(root->right, id);

    return root;
}

Node* searchBST(Node *root, int id) {
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return searchBST(root->left, id);

    return searchBST(root->right, id);
}

Node* minimumNode(Node *root) {
    while (root && root->left)
        root = root->left;

    return root;
}

Node* deleteBST(Node *root, int id) {
    if (root == NULL)
        return NULL;

    if (id < root->id)
        root->left = deleteBST(root->left, id);

    else if (id > root->id)
        root->right = deleteBST(root->right, id);

    else {
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }

        Node *temp = minimumNode(root->right);
        root->id = temp->id;
        root->right = deleteBST(root->right, temp->id);
    }

    return root;
}

// ---------- PRODUCT FUNCTIONS ----------

int findIndex(int id) {
    for (int i = 0; i < count; i++) {
        if (inventory[i].id == id)
            return i;
    }
    return -1;
}

void addProduct() {
    if (count >= MAX) {
        printf("\nInventory is full!\n");
        return;
    }

    Product p;

    printf("\nEnter Product ID: ");
    scanf("%d", &p.id);

    if (findIndex(p.id) != -1) {
        printf("Product ID already exists!\n");
        return;
    }

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter Price: ");
    scanf("%f", &p.price);

    if (p.quantity < 0 || p.price < 0) {
        printf("Invalid quantity or price!\n");
        return;
    }

    inventory[count++] = p;
    root = insertBST(root, p.id);

    printf("\nProduct added successfully!\n");
}

void displayProducts() {
    if (count == 0) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\n%-10s %-25s %-12s %-12s\n",
           "ID", "Name", "Quantity", "Price");

    printf("--------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-10d %-25s %-12d Rs.%-10.2f\n",
               inventory[i].id,
               inventory[i].name,
               inventory[i].quantity,
               inventory[i].price);
    }
}

// ---------- BST SEARCH ----------

void searchProductBST() {
    int id;

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    Node *result = searchBST(root, id);

    if (result == NULL) {
        printf("Product not found!\n");
        return;
    }

    int index = findIndex(id);

    if (index != -1) {
        Product p = inventory[index];

        printf("\nProduct Found using BST!\n");
        printf("ID: %d\n", p.id);
        printf("Name: %s\n", p.name);
        printf("Quantity: %d\n", p.quantity);
        printf("Price: Rs. %.2f\n", p.price);
    }
}

// ---------- BINARY SEARCH ----------

void binarySearchProduct() {
    if (count == 0) {
        printf("\nInventory is empty!\n");
        return;
    }

    Product temp[MAX];

    for (int i = 0; i < count; i++)
        temp[i] = inventory[i];

    // Sort products by ID
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (temp[j].id > temp[j + 1].id) {
                Product t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    int id;
    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    int low = 0, high = count - 1;
    int found = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (temp[mid].id == id) {
            found = mid;
            break;
        }
        else if (temp[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }

    if (found == -1) {
        printf("Product not found!\n");
    } else {
        printf("\nProduct Found using Binary Search!\n");
        printf("ID: %d\n", temp[found].id);
        printf("Name: %s\n", temp[found].name);
        printf("Quantity: %d\n", temp[found].quantity);
        printf("Price: Rs. %.2f\n", temp[found].price);
    }
}

// ---------- HEAP SORT ----------

void heapify(Product arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n &&
        arr[left].quantity > arr[largest].quantity)
        largest = left;

    if (right < n &&
        arr[right].quantity > arr[largest].quantity)
        largest = right;

    if (largest != i) {
        Product temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        heapify(arr, n, largest);
    }
}

void rankProducts() {
    if (count == 0) {
        printf("\nInventory is empty!\n");
        return;
    }

    Product temp[MAX];

    for (int i = 0; i < count; i++)
        temp[i] = inventory[i];

    // Build max heap
    for (int i = count / 2 - 1; i >= 0; i--)
        heapify(temp, count, i);

    // Heap sort: produces ascending quantity
    for (int i = count - 1; i > 0; i--) {
        Product t = temp[0];
        temp[0] = temp[i];
        temp[i] = t;

        heapify(temp, i, 0);
    }

    printf("\n===== PRODUCT RANKING =====\n");
    printf("Rank\tID\tName\t\tQuantity\n");

    int rank = 1;

    for (int i = count - 1; i >= 0; i--) {
        printf("%d\t%d\t%-15s\t%d\n",
               rank++,
               temp[i].id,
               temp[i].name,
               temp[i].quantity);
    }
}

// ---------- UPDATE PRODUCT ----------

void updateProduct() {
    int id;

    printf("\nEnter Product ID to update: ");
    scanf("%d", &id);

    int index = findIndex(id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    printf("Enter new product name: ");
    scanf(" %49[^\n]", inventory[index].name);

    printf("Enter new quantity: ");
    scanf("%d", &inventory[index].quantity);

    printf("Enter new price: ");
    scanf("%f", &inventory[index].price);

    if (inventory[index].quantity < 0 ||
        inventory[index].price < 0) {
        printf("Invalid values! Please update again.\n");
        return;
    }

    printf("Product updated successfully!\n");
}

// ---------- DELETE PRODUCT ----------

void deleteProduct() {
    int id;

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);

    int index = findIndex(id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    root = deleteBST(root, id);

    for (int i = index; i < count - 1; i++)
        inventory[i] = inventory[i + 1];

    count--;

    printf("Product deleted successfully!\n");
}

// ---------- MAIN FUNCTION ----------

int main() {
    int choice;

    do {
        printf("\n====================================\n");
        printf(" INVENTORY PRODUCT LOOKUP SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search using BST\n");
        printf("4. Search using Binary Search\n");
        printf("5. Rank Products using Heap Sort\n");
        printf("6. Update Product\n");
        printf("7. Delete Product\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                searchProductBST();
                break;

            case 4:
                binarySearchProduct();
                break;

            case 5:
                rankProducts();
                break;

            case 6:
                updateProduct();
                break;

            case 7:
                deleteProduct();
                break;

            case 8:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 8);

    return 0;
}
