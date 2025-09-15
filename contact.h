#ifndef CONTACT_H
#define CONTACT_H

struct Contact_data
{
    char Name[32];
    char Mobile_number[11];
    char Mail_ID[35];
};


struct Address_book
{
    struct Contact_data contact_details[100];
    int contact_count;
};

/* =============== Function declarations ============================= */
void init_intitalization(struct Address_book *addressbook);
void load_contacts(struct Address_book *addressbook);
void create_contact(struct Address_book *);
void list_contacts(struct Address_book *);
void search_contacts(struct Address_book *addressbook);
void edit_contact(struct Address_book *addressbook);
void delete_contact(struct Address_book *addressbook);
void sort_contacts_by_name(struct Address_book *addressbook);
void save_contacts(struct Address_book *addressbook);

void loading_effect(const char *message, int dots);


#endif // CONTACT_H
// CONTACT_H        