#include "splashkit.h"
#include <string>

const int MAX_EXPENSES = 100;
const int CATEGORY_COUNT = 5;

enum category
{
    FOOD,
    TRANSPORT,
    BILLS,
    FUN,
    OTHER
};

struct expense_data
{
    double amount;
    category type;
    string description;
};

struct budget_data
{
    double limit;
};

// Draws text with a larger font if loaded, otherwise uses default font
void draw_label(string text, color clr, double x, double y, int size = 18)
{
    if (has_font("ui"))
    {
        draw_text(text, clr, "ui", size, x, y);
    }
    else
    {
        draw_text(text, clr, x, y);
    }
}

// Reads text directly inside the SplashKit window
string gui_read_string(string prompt)
{
    rectangle box = rectangle_from(230, 295, 540, 45);
    start_reading_text(box);

    while (reading_text() && !quit_requested())
    {
        process_events();
        clear_screen(COLOR_WHITE);

        // Input box centered in the 1000x680 window
        draw_rectangle(COLOR_BLACK, 200, 220, 600, 200);
        draw_label(prompt, COLOR_BLACK, 230, 250, 18);

        fill_rectangle(COLOR_LIGHT_GRAY, 230, 295, 540, 45);
        draw_rectangle(COLOR_BLACK, 230, 295, 540, 45);
        draw_label(text_input() + "|", COLOR_BLACK, 242, 307, 18);

        draw_label("Type above and press ENTER", COLOR_BLUE, 230, 365, 18);
        refresh_screen(60);
    }

    string result = text_input();
    end_reading_text();
    return result;
}

// Safely reads a whole number inside the window
int gui_read_integer(string prompt)
{
    string line = gui_read_string(prompt);
    while (!is_integer(line) && !quit_requested())
    {
        line = gui_read_string("Enter a whole number! " + prompt);
    }
    if (quit_requested())
    {
        return 0;
    }
    return convert_to_integer(line);
}

// Safely reads a positive decimal number inside the window
double gui_read_double(string prompt)
{
    string line = gui_read_string(prompt);
    while ((!is_double(line) || convert_to_double(line) < 0) && !quit_requested())
    {
        line = gui_read_string("Enter a valid positive number! " + prompt);
    }
    if (quit_requested())
    {
        return 0;
    }
    return convert_to_double(line);
}

// Converts category enum to readable text
string category_to_string(category c)
{
    switch (c)
    {
        case FOOD: return "Food";
        case TRANSPORT: return "Transport";
        case BILLS: return "Bills";
        case FUN: return "Fun";
        default: return "Other";
    }
}

// Formats money to 2 decimal places
string format_money(double value)
{
    int cents = static_cast<int>(value * 100 + 0.5);
    int dollars = cents / 100;
    int rem = cents % 100;
    if (rem < 10)
    {
        return to_string(dollars) + ".0" + to_string(rem);
    }
    return to_string(dollars) + "." + to_string(rem);
}

// Adds a new expense (pass-by-reference for count and item)
bool add_expense(expense_data list[], int &count, const expense_data &item)
{
    if (count >= MAX_EXPENSES)
    {
        return false;
    }
    list[count] = item;
    count++;
    return true;
}

// Deletes an expense by shifting items left
bool delete_expense(expense_data list[], int &count, int index)
{
    if (index < 0 || index >= count)
    {
        return false;
    }

    for (int i = index; i < count - 1; i++)
    {
        list[i] = list[i + 1];
    }
    count--;
    return true;
}

// Increases the current budget (pass-by-reference for budget)
void increase_budget(budget_data &budget, double extra)
{
    budget.limit += extra;
}

// Calculates total spent in one category
double category_total(const expense_data list[], int count, category type)
{
    double total = 0;
    for (int i = 0; i < count; i++)
    {
        if (list[i].type == type)
        {
            total += list[i].amount;
        }
    }
    return total;
}

// Fills the category totals array and returns overall spending
double fill_category_totals(const expense_data list[], int count, double totals[])
{
    double overall_total = 0;
    for (int i = 0; i < CATEGORY_COUNT; i++)
    {
        totals[i] = category_total(list, count, static_cast<category>(i));
        overall_total += totals[i];
    }
    return overall_total;
}

// Returns a pointer to the largest expense, or nullptr if empty
const expense_data* find_largest(const expense_data list[], int count)
{
    if (count == 0)
    {
        return nullptr;
    }

    int max_index = 0;
    for (int i = 1; i < count; i++)
    {
        if (list[i].amount > list[max_index].amount)
        {
            max_index = i;
        }
    }
    return &list[max_index];
}

// Draws a clickable button and checks for mouse click
bool draw_button(string label, double x, double y, double w, double h)
{
    fill_rectangle(COLOR_LIGHT_GRAY, x, y, w, h);
    draw_rectangle(COLOR_BLACK, x, y, w, h);
    draw_label(label, COLOR_BLACK, x + 14, y + 11, 18);

    if (mouse_clicked(LEFT_BUTTON))
    {
        double mx = mouse_x();
        double my = mouse_y();
        if (mx >= x && mx <= x + w && my >= y && my <= y + h)
        {
            return true;
        }
    }
    return false;
}

// Draws the bar chart on the left side of the window
void draw_chart(const double totals[], double overall_total, const budget_data &budget)
{
    color bar_color = COLOR_BLUE;
    if (overall_total > budget.limit)
    {
        bar_color = COLOR_RED;
    }

    double max_val = budget.limit;
    for (int i = 0; i < CATEGORY_COUNT; i++)
    {
        if (totals[i] > max_val)
        {
            max_val = totals[i];
        }
    }
    if (max_val <= 0)
    {
        max_val = 1;
    }

    draw_label("SPENDING BY CATEGORY", COLOR_BLACK, 30, 160, 20);

    for (int i = 0; i < CATEGORY_COUNT; i++)
    {
        double y = 205 + i * 68;
        double bar_width = (totals[i] / max_val) * 250;

        string cat_name = category_to_string(static_cast<category>(i));
        draw_label(cat_name, COLOR_BLACK, 30, y + 7, 18);

        fill_rectangle(bar_color, 140, y, bar_width, 34);
        draw_rectangle(COLOR_BLACK, 140, y, bar_width, 34);

        draw_label("$" + format_money(totals[i]), COLOR_BLACK, 150 + bar_width, y + 7, 18);
    }
}

int main()
{
    expense_data expenses[MAX_EXPENSES];
    int count = 0;
    budget_data budget;

    open_window("Expense Tracker", 1000, 680);

    // Load built-in system font (delete the two lines that don't match your OS)
    load_font("ui", "C:/Windows/Fonts/arial.ttf");                         // Windows
    if (!has_font("ui")) load_font("ui", "/System/Library/Fonts/Supplemental/Arial.ttf"); // macOS
    if (!has_font("ui")) load_font("ui", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"); // Linux

    // Set starting budget inside the GUI window
    budget.limit = gui_read_double("Enter Starting Budget ($):");

    // Allocate category totals array on the heap
    double *totals = new double[CATEGORY_COUNT];

    string status_msg = "Click any button above to manage expenses or budget.";
    bool running = true;

    while (running && !quit_requested())
    {
        process_events();
        clear_screen(COLOR_WHITE);

        double overall_total = fill_category_totals(expenses, count, totals);

        // Top clickable buttons
        bool add_clicked      = draw_button("Add Expense", 25, 20, 165, 42);
        bool del_clicked      = draw_button("Delete Expense", 205, 20, 185, 42);
        bool set_bud_clicked  = draw_button("Set Budget", 405, 20, 155, 42);
        bool inc_bud_clicked  = draw_button("Increase Budget", 575, 20, 195, 42);
        bool quit_clicked     = draw_button("Quit", 785, 20, 110, 42);

        // Budget and remaining balance summary
        double remaining = budget.limit - overall_total;
        draw_label("Total Spent: $" + format_money(overall_total) +
                   "   |   Budget: $" + format_money(budget.limit),
                   COLOR_BLACK, 30, 82, 20);

        if (overall_total > budget.limit)
        {
            draw_label("WARNING: OVER BUDGET by $" + format_money(overall_total - budget.limit) + "!",
                       COLOR_RED, 30, 112, 18);
        }
        else
        {
            draw_label("Status: Within Budget ($" + format_money(remaining) + " left)",
                       COLOR_DARK_GREEN, 30, 112, 18);
        }

        // Left side: Bar chart
        draw_chart(totals, overall_total, budget);

        // Bottom left: Largest expense using pointer
        const expense_data* largest = find_largest(expenses, count);
        if (largest == nullptr)
        {
            draw_label("Largest Expense: None", COLOR_BLACK, 30, 555, 18);
        }
        else
        {
            draw_label("Largest: $" + format_money(largest->amount) + " (" +
                       category_to_string(largest->type) + " - " + largest->description + ")",
                       COLOR_BLACK, 30, 555, 18);
        }

        // Right side: Expense list box
        draw_rectangle(COLOR_BLACK, 530, 155, 440, 440);
        draw_label("EXPENSE LIST (" + to_string(count) + ")", COLOR_BLACK, 545, 168, 20);

        if (count == 0)
        {
            draw_label("No expenses recorded.", COLOR_GRAY, 545, 205, 18);
        }
        else
        {
            int limit_show = count;
            if (limit_show > 12)
            {
                limit_show = 12;
            }

            for (int i = 0; i < limit_show; i++)
            {
                string row = to_string(i + 1) + ". [" + category_to_string(expenses[i].type) +
                             "] $" + format_money(expenses[i].amount) + " - " + expenses[i].description;
                draw_label(row, COLOR_BLACK, 545, 205 + i * 30, 18);
            }
        }

        // Bottom status message
        draw_label(status_msg, COLOR_BLUE, 30, 630, 18);

        refresh_screen(60);

        // Handle button clicks
        if (add_clicked)
        {
            expense_data item;
            item.amount = gui_read_double("Amount ($):");
            int cat_num = gui_read_integer("Category (0=Food 1=Trans 2=Bills 3=Fun 4=Other):");
            if (cat_num < 0 || cat_num >= CATEGORY_COUNT)
            {
                cat_num = 4;
            }
            item.type = static_cast<category>(cat_num);
            item.description = gui_read_string("Short Description:");
            if (item.description == "")
            {
                item.description = "Item";
            }

            if (add_expense(expenses, count, item))
            {
                status_msg = "Added: $" + format_money(item.amount) + " (" + item.description + ")";
            }
            else
            {
                status_msg = "List is full!";
            }
        }
        else if (del_clicked)
        {
            if (count == 0)
            {
                status_msg = "Nothing to delete (list is empty).";
            }
            else
            {
                int num = gui_read_integer("Delete expense number (1 to " + to_string(count) + "):");
                if (delete_expense(expenses, count, num - 1))
                {
                    status_msg = "Deleted expense #" + to_string(num);
                }
                else
                {
                    status_msg = "Invalid expense number.";
                }
            }
        }
        else if (set_bud_clicked)
        {
            budget.limit = gui_read_double("Set New Budget ($):");
            status_msg = "Budget set to $" + format_money(budget.limit);
        }
        else if (inc_bud_clicked)
        {
            double extra = gui_read_double("Amount to Add to Budget ($):");
            increase_budget(budget, extra);
            status_msg = "Added $" + format_money(extra) + " (New Budget: $" + format_money(budget.limit) + ")";
        }
        else if (quit_clicked)
        {
            running = false;
        }
    }

    // Free heap memory before closing
    delete[] totals;
    totals = nullptr;

    close_window("Expense Tracker");
    return 0;
}