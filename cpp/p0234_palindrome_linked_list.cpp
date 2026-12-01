// ListNode is supplied by the caller / LeetCode.
class Solution {
    static ListNode* reverse(ListNode* head) {
        ListNode* previous = nullptr;
        while (head != nullptr) {
            ListNode* next = head->next;
            head->next = previous;
            previous = head;
            head = next;
        }
        return previous;
    }

public:
    bool isPalindrome(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast->next != nullptr && fast->next->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        ListNode* second = reverse(slow->next);
        ListNode* left = head;
        ListNode* right = second;
        bool palindrome = true;
        while (right != nullptr) {
            if (left->val != right->val) {
                palindrome = false;
                break;
            }
            left = left->next;
            right = right->next;
        }
        slow->next = reverse(second);
        return palindrome;
    }
};
