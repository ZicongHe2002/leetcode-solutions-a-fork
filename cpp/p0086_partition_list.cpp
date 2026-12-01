// ListNode is provided by the caller / LeetCode.
class Solution {
public:
    ListNode* partition(ListNode* head, int x) {
        ListNode lowerDummy(0), upperDummy(0);
        auto* lowerTail = &lowerDummy;
        auto* upperTail = &upperDummy;
        while (head != nullptr) {
            auto* next = head->next;
            head->next = nullptr; // Remove old links before joining a different partition.
            if (head->val < x) {
                lowerTail->next = head;
                lowerTail = head;
            } else {
                upperTail->next = head;
                upperTail = head;
            }
            head = next;
        }
        lowerTail->next = upperDummy.next;
        return lowerDummy.next;
    }
};
