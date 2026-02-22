import { defineStore } from 'pinia'

export interface PurchaseItem {
  // total price with tax
  tpt: number
  // ... other fields from table may exist
  [key: string]: any
}

export const usePurchaseStore = defineStore('purchase', {
  state: () => ({
    items: [] as PurchaseItem[]
  }),
  getters: {
    getItems: (state) => state.items
  },
  actions: {
    setItems(items: PurchaseItem[]) {
      this.items = items
    },
    addItem(item: PurchaseItem) {
      this.items.push(item)
    },
    updateItem(index: number, item: Partial<PurchaseItem>) {
      if (index < 0 || index >= this.items.length) return
      this.items[index] = { ...this.items[index], ...item }
    },
    removeItem(index: number) {
      if (index < 0 || index >= this.items.length) return
      this.items.splice(index, 1)
    },
    reset() {
      this.items = []
    }
  }
})


