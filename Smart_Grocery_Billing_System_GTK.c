#include <gtk/gtk.h>
#include <stdio.h>

// Item prices
#define BREAD   200
#define MILK    150
#define EGGS    250
#define RICE    300
#define SUGAR   180
#define OIL     500
#define SOAP    120
#define SHAMPOO 350

// Global totals
static float totalRevenue = 0, totalDiscounts = 0, highestBill = 0;
static int totalCustomers = 0, abandonedCustomers = 0;
static int breadCount = 0, milkCount = 0, eggsCount = 0, riceCount = 0, sugarCount = 0, oilCount = 0, soapCount = 0, shampooCount = 0;

// Widgets
GtkWidget *entry_quantity, *combo_item, *check_member, *check_delivery;
GtkWidget *label_subtotal, *label_total, *label_discount;
GtkListStore *store;

// Current subtotal
static float subtotal = 0;

// Helper: add item to TreeView and update subtotal
void add_item(GtkButton *button, gpointer user_data) {
    int item = gtk_combo_box_get_active(GTK_COMBO_BOX(combo_item));
    int quantity = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(entry_quantity));
    float price = 0;
    const char *name;

    switch (item) {
        case 0: price = BREAD; name = "Bread"; breadCount += quantity; break;
        case 1: price = MILK; name = "Milk"; milkCount += quantity; break;
        case 2: price = EGGS; name = "Eggs"; eggsCount += quantity; break;
        case 3: price = RICE; name = "Rice"; riceCount += quantity; break;
        case 4: price = SUGAR; name = "Sugar"; sugarCount += quantity; break;
        case 5: price = OIL; name = "Oil"; oilCount += quantity; break;
        case 6: price = SOAP; name = "Soap"; soapCount += quantity; break;
        case 7: price = SHAMPOO; name = "Shampoo"; shampooCount += quantity; break;
        default: return;
    }

    float lineTotal = price * quantity;
    if (quantity > 20) lineTotal -= lineTotal * 0.10;
    else if (quantity > 10) lineTotal -= lineTotal * 0.05;

    subtotal += lineTotal;

    GtkTreeIter iter;
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
                       0, name,
                       1, price,
                       2, quantity,
                       3, lineTotal,
                       -1);

    char buf[64];
    sprintf(buf, "Subtotal: %.2f PKR", subtotal);
    gtk_label_set_text(GTK_LABEL(label_subtotal), buf);
}

// Finalize bill logic
void finalize_bill(GtkButton *button, gpointer user_data) {
    float discount = 0, memberDiscount = 0, surcharge = 0, total;
    gboolean member = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_member));
    gboolean delivery = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_delivery));

    if (subtotal > 5000)
        discount = subtotal * 0.10;
    else if (subtotal > 3000)
        discount = subtotal * 0.05;

    float afterDiscount = subtotal - discount;
    if (member) {
        memberDiscount = afterDiscount * 0.05;
        afterDiscount -= memberDiscount;
    }

    if (delivery && afterDiscount < 2000)
        surcharge = 200;

    total = afterDiscount + surcharge;

    // Update totals
    totalRevenue += total;
    totalDiscounts += discount + memberDiscount;
    totalCustomers++;
    if (total > highestBill) highestBill = total;

    char msg[512];
    sprintf(msg,
        "Final Bill\n\nSubtotal: %.2f\nDiscounts: %.2f\nMember Disc: %.2f\nSurcharge: %.2f\n\nTOTAL: %.2f PKR",
        subtotal, discount, memberDiscount, surcharge, total);
    GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO, GTK_BUTTONS_OK, "%s", msg);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);

    subtotal = 0;
    gtk_list_store_clear(store);
    gtk_label_set_text(GTK_LABEL(label_subtotal), "Subtotal: 0.00 PKR");
    gtk_label_set_text(GTK_LABEL(label_total), "Total: 0.00 PKR");
}

// End of day report
void show_report(GtkButton *button, gpointer user_data) {
    char mostItem[32] = "Bread";
    int maxCount = breadCount;
    if (milkCount > maxCount) { maxCount = milkCount; sprintf(mostItem, "Milk"); }
    if (eggsCount > maxCount) { maxCount = eggsCount; sprintf(mostItem, "Eggs"); }
    if (riceCount > maxCount) { maxCount = riceCount; sprintf(mostItem, "Rice"); }
    if (sugarCount > maxCount) { maxCount = sugarCount; sprintf(mostItem, "Sugar"); }
    if (oilCount > maxCount) { maxCount = oilCount; sprintf(mostItem, "Oil"); }
    if (soapCount > maxCount) { maxCount = soapCount; sprintf(mostItem, "Soap"); }
    if (shampooCount > maxCount) { maxCount = shampooCount; sprintf(mostItem, "Shampoo"); }

    char msg[512];
    sprintf(msg,
        "End of Day Report\n\n"
        "Total Customers: %d\n"
        "Abandoned: %d\n"
        "Total Revenue: %.2f\n"
        "Total Discounts: %.2f\n"
        "Highest Bill: %.2f\n"
        "Most Purchased Item: %s (%d sold)",
        totalCustomers, abandonedCustomers, totalRevenue, totalDiscounts, highestBill, mostItem, maxCount);

    GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO, GTK_BUTTONS_OK, "%s", msg);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

// Main UI setup
int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Smart Grocery Billing System");
    gtk_window_set_default_size(GTK_WINDOW(window), 700, 500);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    // Combobox for items
    combo_item = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_item), "Bread");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_item), "Milk");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_item), "Eggs");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_item), "Rice");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_item), "Sugar");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_item), "Oil");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_item), "Soap");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_item), "Shampoo");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_item), 0);

    // Quantity
    entry_quantity = gtk_spin_button_new_with_range(1, 100, 1);

    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(hbox), gtk_label_new("Select Item:"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), combo_item, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), gtk_label_new("Quantity:"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), entry_quantity, FALSE, FALSE, 0);

    GtkWidget *btnAdd = gtk_button_new_with_label("Add Item");
    g_signal_connect(btnAdd, "clicked", G_CALLBACK(add_item), NULL);
    gtk_box_pack_start(GTK_BOX(hbox), btnAdd, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox, FALSE, FALSE, 0);

    // TreeView for bill
    store = gtk_list_store_new(4, G_TYPE_STRING, G_TYPE_FLOAT, G_TYPE_INT, G_TYPE_FLOAT);
    GtkWidget *tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "Item", gtk_cell_renderer_text_new(), "text", 0, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "Price", gtk_cell_renderer_text_new(), "text", 1, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "Qty", gtk_cell_renderer_text_new(), "text", 2, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree), -1, "Line Total", gtk_cell_renderer_text_new(), "text", 3, NULL);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_vexpand(scroll, TRUE);
    gtk_container_add(GTK_CONTAINER(scroll), tree);
    gtk_box_pack_start(GTK_BOX(vbox), scroll, TRUE, TRUE, 0);

    // Options
    check_member = gtk_check_button_new_with_label("Member Discount (5%)");
    check_delivery = gtk_check_button_new_with_label("Delivery (+200 if <2000)");
    gtk_box_pack_start(GTK_BOX(vbox), check_member, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), check_delivery, FALSE, FALSE, 0);

    // Totals
    label_subtotal = gtk_label_new("Subtotal: 0.00 PKR");
    label_total = gtk_label_new("Total: 0.00 PKR");
    label_discount = gtk_label_new("Discounts: 0.00 PKR");

    GtkWidget *hboxTotals = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(hboxTotals), label_subtotal, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hboxTotals), label_total, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hboxTotals), label_discount, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hboxTotals, FALSE, FALSE, 0);

    // Buttons
    GtkWidget *btnFinalize = gtk_button_new_with_label("Finalize Bill");
    g_signal_connect(btnFinalize, "clicked", G_CALLBACK(finalize_bill), NULL);

    GtkWidget *btnReport = gtk_button_new_with_label("End of Day Report");
    g_signal_connect(btnReport, "clicked", G_CALLBACK(show_report), NULL);

    GtkWidget *hboxBtn = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(hboxBtn), btnFinalize, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(hboxBtn), btnReport, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hboxBtn, FALSE, FALSE, 0);

    gtk_widget_show_all(window);
    gtk_main();
    return 0;
}
