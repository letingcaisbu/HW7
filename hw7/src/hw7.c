#define _POSIX_C_SOURCE 200809L
#include "../include/hw7.h"

bst_sf *insert_bst_sf(matrix_sf *mat, bst_sf *root)
{
    // Creates new root node if root is NULL
    if (root == NULL)
    {
        bst_sf *node = malloc(sizeof(bst_sf));
        node->mat = mat;
        node->left_child = NULL;
        node->right_child = NULL;
        return node;
    }

    // Assign the new node based on its name value.
    if (mat->name < root->mat->name)
    {
        // Recusively call the function on the next node;
        root->left_child = insert_bst_sf(mat, root->left_child);
    }
    else
    {
        // Recusively call the function on the next node;
        root->right_child = insert_bst_sf(mat, root->right_child);
    }

    // Return the root node
    return root;
}

matrix_sf *find_bst_sf(char name, bst_sf *root)
{
    // Check if root/current node is NULL
    if (root == NULL)
    {
        return NULL;
    }

    // Checks the name
    if (name == root->mat->name)
    {
        return root->mat;
    }
    // Recursively call the bst to find the node with name;
    else if (name < root->mat->name)
    {
        // Calls the left node if name weighs less than the current node's name
        return find_bst_sf(name, root->left_child);
    }
    else
    {
        // Else calls the right node. (Current node name weighs more)
        return find_bst_sf(name, root->right_child);
    }
}

void free_bst_sf(bst_sf *root)
{
    // Avoid calling free on NULL pointers
    if (root == NULL)
    {
        return;
    }

    if (root->left_child != NULL)
    {
        free_bst_sf(root->left_child);
    }

    if (root->right_child != NULL)
    {
        free_bst_sf(root->right_child);
    }

    free(root);
    root = NULL;
}

matrix_sf *add_mats_sf(const matrix_sf *mat1, const matrix_sf *mat2)
{
    // Variable creation for easy access
    unsigned int rows = mat1->num_rows;
    unsigned int col = mat1->num_cols;

    // Memory allocation
    int n = rows * col;
    matrix_sf *result = malloc(sizeof(matrix_sf) + n * sizeof(int));

    // matrix addition
    for (int i = 0; i < n; ++i)
    {
        result->values[i] = mat1->values[i] + mat2->values[i];
    }

    // Fill in the struct
    result->name = 's';
    result->num_rows = rows;
    result->num_cols = col;

    return result;
}

matrix_sf *mult_mats_sf(const matrix_sf *mat1, const matrix_sf *mat2)
{
    // Variable creation for easy access
    unsigned int row = mat1->num_rows;
    unsigned int inner = mat1->num_cols;
    unsigned int col = mat2->num_cols;
    size_t n = (size_t)row * col;

    // Memory allocation
    matrix_sf *result = malloc(sizeof(matrix_sf) + n * sizeof(int));

    // Fill in the struct
    result->name = 'm';
    result->num_rows = row;
    result->num_cols = col;

    // Matrix multiplication
    for (unsigned int i = 0; i < row; ++i)
    {
        for (unsigned int j = 0; j < col; ++j)
        {
            int sum = 0;
            for (unsigned int k = 0; k < inner; ++k)
            {
                // Row major 1 dimensional array access
                int value_a = mat1->values[i * inner + k];
                int value_b = mat2->values[k * col + j];

                sum += value_a * value_b;
            }
            result->values[i * col + j] = sum;
        }
    }

    return result;
}

matrix_sf *transpose_mat_sf(const matrix_sf *mat)
{
    // Varaibles for easy access
    unsigned int row = mat->num_rows;
    unsigned int col = mat->num_cols;
    size_t n = (size_t)row * col;

    // Memory allocation
    matrix_sf *result = malloc(sizeof(matrix_sf) + n * sizeof(int));

    // Fil in the struct
    result->name = 't';

    // Flip the columns and rows when assigning it to the new struct
    result->num_rows = col;
    result->num_cols = row;

    // Transpose the matrix
    for (unsigned int i = 0; i < row; i++)
    {
        for (unsigned int j = 0; j < col; j++)
        {
            // Flip the rows and columns of the elements
            result->values[j * row + i] = mat->values[i * col + j];
        }
    }

    // Return the struct
    return result;
}

matrix_sf *create_matrix_sf(char name, const char *expr)
{
    // Initialize a pointer for the expr string
    const char *p = expr;

    // Skip leading spaces
    while (isspace(*p))
    {
        p++;
    }

    // Parse number of rows and sets the pointer to the character after the number
    unsigned int row = (unsigned int)strtol(p, (char **)&p, 10);

    // Skip spaces
    while (isspace(*p))
    {
        p++;
    }

    // Parse number of columns and sets the pointer to the character after the number
    unsigned int col = (unsigned int)strtol(p, (char **)&p, 10);

    // Skip spaces until '['
    while (isspace(*p))
    {
        p++;
    }
    p++; // skips '['

    size_t n = row * col;
    matrix_sf *result = malloc(sizeof(matrix_sf) + n * sizeof(int));

    result->name = name;
    result->num_rows = row;
    result->num_cols = col;

    unsigned int index = 0;
    while (index < n)
    {
        // Skip whitespace and semicolons
        while (isspace(*p) || *p == ';')
            p++;

        // Parse next int value
        result->values[index++] = (int)strtol(p, (char **)&p, 10);
    }

    return result;
}

// Helper function to determine the precedence of the operators.
// Return -1 if the character is not an operator.
int precedence(char op)
{
    switch (op)
    {
    case '\'':
        return 3;
    case '*':
        return 2;
    case '+':
        return 1;
    case '(':
        return 0;
    default:
        return -1;
    }
}

char *infix2postfix_sf(char *infix)
{
    // Memory allocation
    int len = (int)strlen(infix);
    char *result = malloc(len + 1);

    // Initialize stack and tracker
    char *stack = malloc(len); /* operator stack */
    int top = -1;

    // Index of result array
    int j = 0;

    for (int i = 0; i < len; ++i)
    {
        char c = infix[i];

        // Skips whitespace
        if (isspace((unsigned char)c))
        {
            continue;
        }

        if (isalpha((unsigned char)c))
        {
            // Add operand to result array
            result[j++] = c;
        }
        else if (c == '(')
        {
            // Push to stack when starting parenthese
            stack[++top] = c;
        }
        else if (c == ')')
        {
            // Pop everything off the stack until meeting the starting parenthese
            while (stack[top] != '(')
            {
                result[j++] = stack[top--];
            }
            // Pop the starting parenthese
            if (stack[top] == '(')
                top--; /* pop '(' */
            else
            {
                // IDK something must have went really wrong to get to this
                break;
            }
        }
        else
        {
            // When detecting operator
            int prec_c = precedence(c);
            /* only pop while there is an operator with higher or equal precedence */
            while (precedence(stack[top]) >= prec_c)
            {
                result[j++] = stack[top--];
            }
            // Push operator to stack
            stack[++top] = c;
        }
    }

    // Pop everything off the stack
    while (top != -1)
    {
        result[j++] = stack[top--];
    }

    // Terminate the string
    result[j] = '\0';

    /* shrink to fit */
    char *shrink = realloc(result, j + 1);
    free(stack);
    return shrink;
}

// Helper to determing if the matrix needs to be freed
static inline int is_temporary_mat(const matrix_sf *m)
{
    return m && !isalpha((unsigned char)m->name);
}

matrix_sf *evaluate_expr_sf(char name, char *expr, bst_sf *root)
{
    char *postfix = infix2postfix_sf(expr);

    // Memory allocation
    int length = (int)strlen(postfix);
    matrix_sf **stack = malloc(sizeof(matrix_sf *) * (length + 1));

    // Helper Varaibles
    int top = -1;
    matrix_sf *result = NULL;

    for (int i = 0; i < length; ++i)
    {
        char c = postfix[i];

        if (isalpha((unsigned char)c))
        // Add array to stack
        {
            matrix_sf *m = find_bst_sf(c, root);
            stack[++top] = m;
        }
        else if (c == '\'')
        // Perform transposition
        {
            matrix_sf *operand = stack[top--];
            matrix_sf *t = transpose_mat_sf(operand);
            t->name = '#';
            // Free the element if operand is temporaray
            if (is_temporary_mat(operand))
            {
                free(operand);
            }
            stack[++top] = t;
        }
        else if (c == '+' || c == '*')
        {
            matrix_sf *right = stack[top--];
            matrix_sf *left = stack[top--];
            matrix_sf *res = NULL;

            if (c == '+')
            // Add the array
            {
                res = add_mats_sf(left, right);
            }
            else
            // Multiply the array
            {
                res = mult_mats_sf(left, right);
            }

            res->name = '#';

            // Free the elements if they are temporaray
            if (is_temporary_mat(left))
            {
                free(left);
            }
            if (is_temporary_mat(right))
            {
                free(right);
            }

            stack[++top] = res;
        }
        else
        {
            continue;
        }
    }

    result = stack[top];
    result->name = name;

    // free helpers
    free(stack);
    free(postfix);

    return result;
}

matrix_sf *execute_script_sf(char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
        return NULL;

    char *line = NULL;
    size_t bufsize = 0;
    ssize_t linelen;

    bst_sf *root = NULL;
    char last_name = '\0';

    while ((linelen = getline(&line, &bufsize, file)) != -1)
    {
        // Trim leading spaces
        char *ptr = line;
        while (isspace((unsigned char)*ptr))
            ptr++;

        // Get LHS matrix name
        char matrix_name = *ptr;
        last_name = matrix_name;

        // Skip to '='
        ptr++;
        while (isspace((unsigned char)*ptr))
            ptr++;
        if (*ptr != '=')
            continue;
        ptr++;
        while (isspace((unsigned char)*ptr))
            ptr++;

        // Remove trailing newline
        char *newline = strchr(ptr, '\n');
        if (newline)
            *newline = '\0';

        matrix_sf *m;
        if (isdigit((unsigned char)*ptr))
        {
            // Matrix definition
            m = create_matrix_sf(matrix_name, ptr);
        }
        else
        {
            // Formula
            m = evaluate_expr_sf(matrix_name, ptr, root);
        }

        // Insert and update root
        root = insert_bst_sf(m, root);
    }

    free(line);
    fclose(file);

    return find_bst_sf(last_name, root);
}

matrix_sf *copy_matrix(unsigned int num_rows, unsigned int num_cols, int values[])
{
    matrix_sf *m = malloc(sizeof(matrix_sf) + num_rows * num_cols * sizeof(int));
    m->name = '?';
    m->num_rows = num_rows;
    m->num_cols = num_cols;
    memcpy(m->values, values, num_rows * num_cols * sizeof(int));
    return m;
}

// Don't touch this function. It's used by the testing framework.
// It's been left here in case it helps you debug and test your code.
void print_matrix_sf(matrix_sf *mat)
{
    assert(mat != NULL);
    assert(mat->num_rows <= 1000);
    assert(mat->num_cols <= 1000);
    printf("%d %d ", mat->num_rows, mat->num_cols);
    for (unsigned int i = 0; i < mat->num_rows * mat->num_cols; i++)
    {
        printf("%d", mat->values[i]);
        if (i < mat->num_rows * mat->num_cols - 1)
            printf(" ");
    }
    printf("\n");
}
