// ***
// *** You MUST modify this file
// ***

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"

// DO NOT MODIFY FROM HERE --->>>
void deleteTreeNode(TreeNode * tr)
{
  if (tr == NULL)
    {
      return;
    }
  deleteTreeNode (tr -> left);
  deleteTreeNode (tr -> right);
  free (tr);
}

void freeTree(Tree * tr)
{
  if (tr == NULL)
    {
      // nothing to delete
      return;
    }
  deleteTreeNode (tr -> root);
  free (tr);
}

static void preOrderTraversal(TreeNode * tn, FILE * fptr)
{
  if (tn == NULL)
    {
      return;
    }
  fprintf(fptr, "%d\n", tn -> value);
  preOrderTraversal(tn -> left, fptr);
  preOrderTraversal(tn -> right, fptr);
}

void preOrderToFile(Tree * tr, char * filename)
{
  if (tr == NULL)
    {
      return;
    }
  FILE * fptr = fopen(filename, "w");
  preOrderTraversal(tr -> root, fptr);
  fclose (fptr);
}
// <<<--- UNTIL HERE

int findIndex(int * arr, int size, int value)
{
  for (int i = 0; i < size; i++)
    {
      if (arr[i] == value)
        {
          return i;
        }
    }
  return -1; // not found
}

TreeNode * buildHelper(int * inArray, int * postArray, int inStart, int inEnd, int * postIndex)
{
  if (inStart > inEnd)
    {
      return NULL;
    }
  int rootValue = postArray[*postIndex];
  (*postIndex)--;

  //int value = postArray[*postIndex];
  //(*postIndex)--;

  TreeNode * node = (TreeNode *)malloc(sizeof(TreeNode));
  node -> value = rootValue;
  node -> left = NULL;
  node -> right = NULL;
  
  int inIndex = findIndex(inArray, inEnd + 1, rootValue);

  node -> right = buildHelper(inArray, postArray, inIndex + 1, inEnd, postIndex);
  node -> left = buildHelper(inArray, postArray, inStart, inIndex - 1, postIndex);

  return node;
}
// ***
// *** You MUST modify the follow function
// ***

#ifdef TEST_BUILDTREE
// Consider the algorithm posted on
// https://www.geeksforgeeks.org/construct-a-binary-tree-from-postorder-and-inorder/
// Feel free to add helper functions
// inArray: an integer array containing the in-order traversal output
// postArray: an integer array containing the post-order traversal output
// size: number of integers in inArray or postArray
Tree * buildTree(int * inArray, int * postArray, int size)
{
  if (inArray == NULL || postArray == NULL || size <= 0)
    {
      return NULL;
    }
  Tree * tr = (Tree *)malloc(sizeof(Tree));
  int postIndex = size - 1;
  tr -> root = buildHelper(inArray, postArray, 0, size - 1, &postIndex);
  return tr;
}
#endif
