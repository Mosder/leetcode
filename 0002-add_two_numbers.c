/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
	// define carry integer
	int carry = 0;
	// create guard to avoid having to remember previous element
	struct ListNode result_guard;
	result_guard.next = NULL;
	struct ListNode *curr_result = &result_guard;
	// handle addition while both lists have remaining elements
	while (l1 && l2) {
		// include carry in the sum
		int sum = l1->val + l2->val + carry;
		// calculate new carry
		carry = sum / 10;
		// create new result node
		struct ListNode *new_res_node = (struct ListNode*) malloc(sizeof(struct ListNode));
		new_res_node->next = NULL;
		curr_result->next = new_res_node;
		curr_result = new_res_node;
		// set new result node's value
		curr_result->val = sum % 10;
		// move forwards in lists
		l1 = l1->next;
		l2 = l2->next;
	}
	// handle remaining list (if lists have different lengths)
	// same as above, but only one list
	struct ListNode *remaining = l1 ? l1 : l2;
	while (remaining) {
		int sum = remaining->val + carry;
		carry = sum / 10;
		struct ListNode *new_res_node = (struct ListNode*) malloc(sizeof(struct ListNode));
		new_res_node->next = NULL;
		curr_result->next = new_res_node;
		curr_result = new_res_node;
		curr_result->val = sum % 10;
		remaining = remaining->next;
	}
	// don't forget to handle remaining carry if it exists
	if (carry) {
		struct ListNode *new_res_node = (struct ListNode*) malloc(sizeof(struct ListNode));
		new_res_node->next = NULL;
		curr_result->next = new_res_node;
		curr_result = new_res_node;
		curr_result->val = carry;
	}
	// return result pointer (next of guard)
	struct ListNode *result = result_guard.next;
	return result;
}

