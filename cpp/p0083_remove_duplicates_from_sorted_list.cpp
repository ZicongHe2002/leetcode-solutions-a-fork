// ListNode is supplied by the online judge or the local test harness.
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        auto* current = head;
        while (current != nullptr && current->next != nullptr) {
            if (current->val == current->next->val) {
                current->next = current->next->next;
            } else {
                current = current->next;
            }
        }
        return head;
    }
};
