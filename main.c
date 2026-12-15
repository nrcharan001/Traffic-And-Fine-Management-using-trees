#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#define max(a,b)(a>b?a:b)

typedef struct locs_tag locations;
typedef struct vehicle_tag vehicle;
typedef struct violations_tag violations;
typedef struct PaymentNode ayments;

//using avl trees for every node

typedef struct vehicle_tag{
    char reg_no[15];        //key =1
    char owner_name[30];
    long long int phone_no;
    char *address;
    int total_fines_accured;    //key=2
    int total_fines_paid;       //key=3
    float pending_amount;         //key=4
    int no_of_violations;       //key=5
    int no_of_unpaid_violations; //key=6
    struct vehicle_tag *right;
    struct vehicle_tag *left;
    int height;
}vehicle;

typedef struct locs_tag{
    int location_id;
    char area[60];
    int no_of_violations;   //key 1
    int revenue_generated;   //key 2
    struct locs_tag *left;
    struct locs_tag *right;
    int height;
}locations;

typedef struct violations_tag{
    int violation_id;
    vehicle *vh;
    locations *loc;
    int type_vio;
    char datetime[20];
    bool ispaid;
    float fine_amount;
    struct violations_tag *left;
    struct violations_tag *right;
    int height;
}violations;


typedef struct PaymentNode {
    int transaction_id;
    violations *violation;
    float amount_paid;
    char payment_mode[20];
    char date[11];
    char *reg_no;
    struct PaymentNode *next;
}payments;

//type vio _maping
/*0  ->  illegal parking
 1 -> over-speeding
 2 -> red-light jump
 3 -> helmet/seatbelt infraction
 4 -> others
 */

int height_vehicles(vehicle *root){
    if(root==NULL){
        return 0;
    }
    return root->height;
}

vehicle *root_vehicles=NULL;
violations *root_violations=NULL;
payments *head_payments=NULL;
locations *root_locations=NULL;

int balance_vehicles(vehicle *root){
    return height_vehicles(root->left)-height_vehicles(root->right);
}

int height_locations(locations *root){
    if(root==NULL){
        return 0;
    }
    return root->height;
}

int balance_locations(locations *root){
    return height_locations(root->left)-height_locations(root->right);
}

int height_violations(violations *root){
    if(root==NULL){
        return 0;
    }
    return root->height;
}

int balance_violations(violations *root){
    return height_violations(root->left)-height_violations(root->right);
}

vehicle *right_rotate_vehicles(vehicle *y){
    vehicle *x=y->left;
    vehicle *T2=x->right;
    x->right=y;
    y->left=T2;
    y->height=1+max(height_vehicles(y->left),height_vehicles(y->right));
    x->height=1+max(height_vehicles(x->left),height_vehicles(x->right));
    return x;
}

vehicle *left_rotate_vehicles(vehicle *x){
    vehicle *y=x->right;
    vehicle *T2=y->left;
    y->left=x;
    x->right=T2;
    x->height=1+max(height_vehicles(x->left),height_vehicles(x->right));
    y->height=1+max(height_vehicles(y->left),height_vehicles(y->right));
    return y;
}
locations *right_rotate_locations(locations *y){
    locations *x=y->left;
    locations *T2=x->right;
    x->right=y;
    y->left=T2;
    y->height=1+max(height_locations(y->left),height_locations(y->right));
    x->height=1+max(height_locations(x->left),height_locations(x->right));
    return x;
}

locations *left_rotate_locations(locations *x){
    locations *y=x->right;
    locations *T2=y->left;
    y->left=x;
    x->right=T2;
    x->height=1+max(height_locations(x->left),height_locations(x->right));
    y->height=1+max(height_locations(y->left),height_locations(y->right));
    return y;
}

violations *right_rotate_violations(violations *y){
    violations *x=y->left;
    violations *T2=x->right;
    x->right=y;
    y->left=T2;
    y->height=1+max(height_violations(y->left),height_violations(y->right));
    x->height=1+max(height_violations(x->left),height_violations(x->right));
    return x;
}

violations *left_rotate_violations(violations *x){
    violations *y=x->right;
    violations *T2=y->left;
    y->left=x;
    x->right=T2;
    x->height=1+max(height_violations(x->left),height_violations(x->right));
    y->height=1+max(height_violations(y->left),height_violations(y->right));
    return y;
}
// insert function for violations avl tree


violations* insert_violations(violations *root, violations *new_node){
    if(root==NULL){
        return new_node;
    }
    if(new_node->violation_id<root->violation_id){
        root->left=insert_violations(root->left,new_node);
    }
    else if(new_node->violation_id>root->violation_id){
        root->right=insert_violations(root->right,new_node);
    }
    else{
        return root;
    }
    root->height=1+max(height_violations(root->left),height_violations(root->right));
    int balance=balance_violations(root);
    if(balance>1 && new_node->violation_id<root->left->violation_id){
        return right_rotate_violations(root);
    }
    if(balance<-1 && new_node->violation_id>root->right->violation_id){
        return left_rotate_violations(root);
    }
    if(balance>1 && new_node->violation_id>root->left->violation_id){
        root->left=left_rotate_violations(root->left);
        return right_rotate_violations(root);
    }
    if(balance<-1 && new_node->violation_id<root->right->violation_id){
        root->right=right_rotate_violations(root->right);
        return left_rotate_violations(root);
    }
    return root;
}


locations* insert_locations(locations *root, locations *new_node){
    if(root==NULL){
        return new_node;
    }
    if(new_node->location_id<root->location_id){
        root->left=insert_locations(root->left,new_node);
    }
    else if(new_node->location_id>root->location_id){
        root->right=insert_locations(root->right,new_node);
    }
    else{
        return root;
    }
    root->height=1+max(height_locations(root->left),height_locations(root->right));
    int balance=balance_locations(root);
    if(balance>1 && new_node->location_id<root->left->location_id){
        return right_rotate_locations(root);
    }
    if(balance<-1 && new_node->location_id>root->right->location_id){
        return left_rotate_locations(root);
    }
    if(balance>1 && new_node->location_id>root->left->location_id){
        root->left=left_rotate_locations(root->left);
        return right_rotate_locations(root);
    }
    if(balance<-1 && new_node->location_id<root->right->location_id){
        root->right=right_rotate_locations(root->right);
        return left_rotate_locations(root);
    }
    return root;
}

//insert fucntion for vehicles avl tree
//1

vehicle* insert_vehicles(vehicle *root, vehicle *new_node){
    if(root==NULL){
        return new_node;
    }
    if(strcmp(new_node->reg_no,root->reg_no)<0){
        root->left=insert_vehicles(root->left,new_node);
    }
    else if(strcmp(new_node->reg_no,root->reg_no)>0){
        root->right=insert_vehicles(root->right,new_node);
    }
    else{
        return root;
    }
    root->height=1+max(height_vehicles(root->left),height_vehicles(root->right));
    int balance=balance_vehicles(root);
    if(balance>1 && strcmp(new_node->reg_no,root->left->reg_no)<0){
        return right_rotate_vehicles(root);
    }
    if(balance<-1 && strcmp(new_node->reg_no,root->right->reg_no)>0){
        return left_rotate_vehicles(root);
    }
    if(balance>1 && strcmp(new_node->reg_no,root->left->reg_no)>0){
        root->left=left_rotate_vehicles(root->left);
        return right_rotate_vehicles(root);
    }
    if(balance<-1 && strcmp(new_node->reg_no,root->right->reg_no)<0){
        root->right=right_rotate_vehicles(root->right);
        return left_rotate_vehicles(root);
    }
    return root;
}

void H_find_vehicles_by_owner_name(char *owner_name,vehicle *ptr){
    if(ptr==NULL){
        return;
    }
    if(strcmp(ptr->owner_name,owner_name)==0){
        printf("Vehicle Registration Number: %s\n",ptr->reg_no);
        printf("Owner Name: %s\n",ptr->owner_name);
        printf("Phone Number: %lld\n",ptr->phone_no);
        printf("Address: %s\n",ptr->address);
        printf("Total Fines Accrued: %d\n",ptr->total_fines_accured);
        printf("Total Fines Paid: %d\n",ptr->total_fines_paid);
        printf("Pending Amount: %.2f\n",ptr->pending_amount);
        printf("Number of Violations: %d\n",ptr->no_of_violations);
        printf("Number of Unpaid Violations: %d\n",ptr->no_of_unpaid_violations);
    }
    H_find_vehicles_by_owner_name(owner_name,ptr->left);
    H_find_vehicles_by_owner_name(owner_name,ptr->right);
    return;
}

vehicle *H_find_vehicles_by_reg_no(char *reg_no,vehicle *ptr){
    if(ptr==NULL){
        return NULL;
    }
    if(strcmp(ptr->reg_no,reg_no)==0){
        return ptr;
    }
    if(strcmp(ptr->reg_no,reg_no)>0){
        return H_find_vehicles_by_reg_no(reg_no,ptr->left);
    }
    else{
        return H_find_vehicles_by_reg_no(reg_no,ptr->right);
    }
}

violations *H_find_violations_by_id(int violation_id,violations *ptr){
    if(ptr==NULL){
        return NULL;
    }
    if(ptr->violation_id==violation_id){
        return ptr;
    }
    if(ptr->violation_id>violation_id){
        return H_find_violations_by_id(violation_id,ptr->left);
    }
    else{
        return H_find_violations_by_id(violation_id,ptr->right);
    }
}


locations *H_find_locations_by_id(int location_id,locations *ptr){
    if(ptr==NULL){
        return NULL;
    }
    if(ptr->location_id==location_id){
        return ptr;
    }
    if(ptr->location_id>location_id){
        return H_find_locations_by_id(location_id,ptr->left);
    }
    else{
        return H_find_locations_by_id(location_id,ptr->right);
    }
}

//date = 12:43 12/08/2026

int H_compare_dates(char *date1,char *date2){
    int day1,month1,year1,hour1,minute1;
    int day2,month2,year2,hour2,minute2;
    sscanf(date1,"%d:%d %d/%d/%d",&hour1,&minute1,&day1,&month1,&year1);
    sscanf(date2,"%d:%d %d/%d/%d",&hour2,&minute2,&day2,&month2,&year2);
    if(year1<year2){
        return -1;
    }
    else if(year1>year2){
        return 1;
    }
    else{
        if(month1<month2){
            return -1;
        }
        else if(month1>month2){
            return 1;
        }
        else{
            if(day1<day2){
                return -1;
            }
            else if(day1>day2){
                return 1;
            }
            else{
                if(hour1<hour2){
                    return -1;
                }
                else if(hour1>hour2){
                    return 1;
                }
                else{
                    if(minute1<minute2){
                        return -1;
                    }
                    else if(minute1>minute2){
                        return 1;
                    }
                    else{
                        return 0;
                    }
                }
            }
        }
    }
}

void insert_vehicles_heap(vehicle **arr,int n,int i,int(*cmp)(vehicle*,vehicle*)){
    int largest=i;
    int left=2*i+1;
    int right=2*i+2;
    if(left<n && cmp(arr[left],arr[largest])>0){
        largest=left;
    }
    if(right<n && cmp(arr[right],arr[largest])>0){
        largest=right;
    }
    if(largest!=i){
        vehicle *temp=arr[i];
        arr[i]=arr[largest];
        arr[largest]=temp;
        insert_vehicles_heap(arr,n,largest,cmp);
    }
}
void heapsort_vehicles(vehicle **arr,int n,int(*cmp)(vehicle*,vehicle*)){
    for(int i=n/2-1;i>=0;i--){
        insert_vehicles_heap(arr,n,i,cmp);
    }
    for(int i=n-1;i>=0;i--){
        vehicle *temp=arr[0];
        arr[0]=arr[i];
        arr[i]=temp;
        insert_vehicles_heap(arr,i,0,cmp);
    }
}



int compare_vehicle_key1(vehicle *a,vehicle *b){
    return b->total_fines_accured-a->total_fines_accured;
}

int compare_vehicle_key2(vehicle *a,vehicle *b){
    return b->total_fines_paid-a->total_fines_paid;
}

int compare_vehicle_key3(vehicle *a,vehicle *b){
    return b->pending_amount-a->pending_amount;
}

int compare_vehicle_key4(vehicle *a,vehicle *b){
    return b->no_of_violations-a->no_of_violations;
}

int compare_vehicle_key5(vehicle *a,vehicle *b){
    return b->no_of_unpaid_violations-a->no_of_unpaid_violations;
}

int compare_vehicle_key6(vehicle *a,vehicle *b){
    return strcmp(b->reg_no,a->reg_no);
} 

//insert vehicle based on reg no into avl
void insert_vehicle(char *name,char *reg_no,long long int phone_no,char *address){
    vehicle *new_node=(vehicle*)malloc(sizeof(vehicle));
    strcpy(new_node->owner_name,name);
    strcpy(new_node->reg_no,reg_no);
    new_node->phone_no=phone_no;
    new_node->address=(char*)malloc(strlen(address)+1);
    strcpy(new_node->address,address);
    new_node->total_fines_accured=0;
    new_node->total_fines_paid=0;
    new_node->pending_amount=0;
    new_node->no_of_violations=0;
    new_node->no_of_unpaid_violations=0;
    new_node->left=NULL;
    new_node->right=NULL;
    new_node->height=1;
    root_vehicles=insert_vehicles(root_vehicles,new_node);
}
void H_collect_vehicle(vehicle *ptr,vehicle **arr,int *n){
    if(ptr==NULL){
        return;
    }
    arr[*n]=ptr;
    (*n)++;
    H_collect_vehicle(ptr->left,arr,n);
    H_collect_vehicle(ptr->right,arr,n);
}

//7 

void sort_n_display_vehicles_unpaid_violations(){
    vehicle **arr=(vehicle**)malloc(sizeof(vehicle*)*1000);
    int n=0;
    vehicle *ptr=root_vehicles;
    int i=0;
    H_collect_vehicle(ptr,arr,&n);
    heapsort_vehicles(arr,n,compare_vehicle_key5);

    for(int i=0;i<n;i++){
        printf("----------------------------------------\n");
        printf("Vehicle Registration Number: %s\n",arr[i]->reg_no);
        printf("Owner Name: %s\n",arr[i]->owner_name);
        printf("Phone Number: %lld\n",arr[i]->phone_no);
        printf("Address: %s\n",arr[i]->address);
        printf("Total Fines Accrued: %d\n",arr[i]->total_fines_accured);
        printf("Total Fines Paid: %d\n",arr[i]->total_fines_paid);
        printf("Pending Amount: %d\n",arr[i]->pending_amount);
        printf("Number of Violations: %d\n",arr[i]->no_of_violations);
        printf("Number of Unpaid Violations: %d\n \n",arr[i]->no_of_unpaid_violations);
    }
    free(arr);
}



//2

void report_violation(char *reg_no,int violation_id,int location_id,int type_vio,char *date){
    float fine_amount = 0.0;
    switch (type_vio) {
        case 0:  // illegal parking
            fine_amount = 100.0;
            break;
        case 1:  // over-speeding
            fine_amount = 200.0;
            break;
        case 2:  // red-light jump
            fine_amount = 150.0;
            break;
        case 3:  // helmet/seatbelt infraction
            fine_amount = 50.0;
            break;
        case 4:  // others
            fine_amount = 75.0;
            break;
    }

    vehicle *veh;
    veh=H_find_vehicles_by_reg_no(reg_no,root_vehicles);
    if(veh==NULL){
        printf("Vehicle with registration number %s not found.\n", reg_no);
        return;
    }

    locations *loc;
    loc=H_find_locations_by_id(location_id,root_locations);
    if(loc==NULL){
        printf("Location with ID %d not found.\n", location_id);
        return;
    }

    if(veh->no_of_violations > 1){
        fine_amount *= 1.10; // Apply 10% surcharge
    }

    //create new violation node
    violations *new_violation=(violations*)malloc(sizeof(violations));
    new_violation->violation_id=violation_id;
    new_violation->vh=veh;
    new_violation->loc=loc;
    new_violation->type_vio=type_vio;
    strcpy(new_violation->datetime,date);
    new_violation->ispaid=false;
    new_violation->fine_amount=fine_amount;
    root_violations=insert_violations(root_violations,new_violation);
    new_violation->left = NULL;
    new_violation->right = NULL;
    new_violation->height = 1;
    //update vehicle's total fines and violation count
    veh->total_fines_accured += fine_amount;
    veh->pending_amount += fine_amount;
    veh->no_of_violations += 1;
    veh->no_of_unpaid_violations += 1;

    //update location's violation count
    loc->no_of_violations += 1;
    printf("Violation reported successfully for vehicle %s at location %d. Fine amount: %.2f\n", reg_no, location_id, fine_amount);
}

//3

void process_payment(int violation_id,float amount_paid,char *payment_mode,char *date){
    violations *vio=H_find_violations_by_id(violation_id,root_violations);
    if(vio==NULL){
        printf("Violation with ID %d not found.\n", violation_id);
        return;
    }
    if(vio->ispaid){
        printf("Violation with ID %d is already paid.\n", violation_id);
        return;
    }
    if(amount_paid<vio->fine_amount){
        printf("Amount paid is less than the fine amount. Payment failed.\n");
        return;
    }
    vio->ispaid=true;
    vio->vh->total_fines_paid += amount_paid;
    vio->vh->pending_amount -= amount_paid;
    vio->vh->no_of_unpaid_violations -= 1;

    locations *loc=vio->loc;
    loc->revenue_generated += amount_paid;

    //create new payment node
    payments *new_payment=(payments*)malloc(sizeof(payments));
    new_payment->transaction_id=rand()%100000; //random transaction id
    new_payment->violation=vio;
    new_payment->amount_paid=amount_paid;
    strcpy(new_payment->payment_mode,payment_mode);
    strcpy(new_payment->date,date);
    new_payment->reg_no=vio->vh->reg_no;
    new_payment->next=head_payments;
    head_payments=new_payment;

    printf("Payment processed successfully for violation ID %d. Amount paid: %.2f\n", violation_id, amount_paid);
}



//5

void find_violations_by_location_id(int location_id, violations *ptr) {
    if (ptr == NULL) {
        return;
    }
    char *type_names[5] = {"Illegal Parking", "Over-speeding", "Red-light Jump", "Helmet/Seatbelt Infraction", "Others"};
    find_violations_by_location_id(location_id, ptr->left);

    if (ptr->loc != NULL && ptr->loc->location_id == location_id) {
        
        if (ptr->vh != NULL) {
            printf("\n========================================\n");
            printf("Vehicle Reg No  : %s\n", ptr->vh->reg_no);
            printf("Owner Name      : %s\n", ptr->vh->owner_name);
            printf("Phone Number    : %lld\n", ptr->vh->phone_no);
            printf("Type of violation : %s\n\n", type_names[ptr->type_vio]);
        } else {
            printf("Vehicle Details : Not Available\n");
        }
    }

    find_violations_by_location_id(location_id, ptr->right);
}

//13

void find_pending_violations_by_reg_no(char *reg_no, violations *ptr) {
    if (ptr == NULL) {
        return;
    }
    char *type_names[5] = {"Illegal Parking", "Over-speeding", "Red-light Jump", "Helmet/Seatbelt Infraction", "Others"};
    find_pending_violations_by_reg_no(reg_no, ptr->left);


    if (ptr->vh != NULL && strcmp(ptr->vh->reg_no, reg_no) == 0 && !ptr->ispaid) {
        printf("----------------------------------------\n");
        printf("Violation ID    : %d\n", ptr->violation_id);
        printf("Vehicle Reg No  : %s\n", ptr->vh->reg_no);
        printf("Owner Name      : %s\n", ptr->vh->owner_name);
        printf("Violation Type  : %s\n", type_names[ptr->type_vio]);

        if (ptr->loc != NULL) {
            printf("Location        : %s (ID: %d)\n", ptr->loc->area, ptr->loc->location_id);
        } else {
            printf("Location        : Unknown\n");
        }
        
        printf("Date & Time     : %s\n", ptr->datetime);
        printf("Fine Amount     : %.2f\n", ptr->fine_amount);
        printf("Payment Status  : Unpaid\n\n");
    }

    find_pending_violations_by_reg_no(reg_no, ptr->right);
}


//14

void sort_display_vehicles_pending_amount(){
    vehicle **arr=(vehicle**)malloc(sizeof(vehicle*)*1000);
    int n=0;
    vehicle *ptr=root_vehicles;
    int i=0;
    H_collect_vehicle(ptr,arr,&n);
    heapsort_vehicles(arr,n,compare_vehicle_key3);
    printf("\n===========================================\n");
    printf("  VEHICLES SORTED BY PENDING AMOUNT\n");
    printf("===========================================\n");
    for(int i=0;i<n;i++){
        printf("Vehicle Registration Number: %s\n",arr[i]->reg_no);
        printf("Owner Name: %s\n",arr[i]->owner_name);
        printf("Phone Number: %lld\n",arr[i]->phone_no);
        // printf("Address: %s\n",arr[i]->address);
        // printf("Total Fines Accrued: %d\n",arr[i]->total_fines_accured);
        // printf("Total Fines Paid: %d\n",arr[i]->total_fines_paid);
        printf("Pending Amount: %d\n",arr[i]->pending_amount);
        printf("Number of Violations: %d\n",arr[i]->no_of_violations);
        printf("Number of Unpaid Violations: %d\n",arr[i]->no_of_unpaid_violations);
        printf("----------------------------------------\n\n");
    }
    free(arr);
}

//15

void display_payment_reverse_chronological(){
    payments *ptr=head_payments;
    while(ptr!=NULL){
        printf("----------------------------------------\n");
        printf("Transaction ID  : %d\n", ptr->transaction_id);
        printf("Violation ID    : %d\n", ptr->violation->violation_id);
        printf("Vehicle Reg No  : %s\n", ptr->reg_no);
        printf("Amount Paid     : %.2f\n", ptr->amount_paid);
        printf("Payment Mode    : %s\n", ptr->payment_mode);
        printf("Date            : %s\n", ptr->date);
        ptr=ptr->next;
    }
}

//12

void find_vehicles_by_violation_threshold(int threshold, vehicle *ptr) {
    if (ptr == NULL) {
        return;
    }

    find_vehicles_by_violation_threshold(threshold, ptr->left);

    if (ptr->no_of_violations >= threshold) {
        printf("----------------------------------------\n");
        printf("Vehicle Reg No          : %s\n", ptr->reg_no);
        printf("Owner Name              : %s\n", ptr->owner_name);
        printf("Phone Number            : %lld\n", ptr->phone_no);
        printf("Address                 : %s\n", ptr->address);
        printf("Number of Violations    : %d\n", ptr->no_of_violations);
        printf("Unpaid Violations       : %d\n", ptr->no_of_unpaid_violations);
        printf("Total Fines Accrued     : %d\n", ptr->total_fines_accured);
        printf("Pending Amount          : %d\n\n", ptr->pending_amount);
    }

    find_vehicles_by_violation_threshold(threshold, ptr->right);
}


int violation_counts[5] = {0};
void count_violation_types(violations *ptr){
        if (ptr == NULL) {
            return;
        }
        violation_counts[ptr->type_vio]++;
        count_violation_types(ptr->left);
        count_violation_types(ptr->right);
}

// 10 

void sort_display_violation_types_descending() {
    for (int i = 0; i < 5; i++) {
        violation_counts[i] = 0;
    }
    count_violation_types(root_violations);
    int indices[5] = {0, 1, 2, 3, 4};
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (violation_counts[indices[i]] < violation_counts[indices[j]]) {
                int temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }
        }
    }
    printf("\n===========================================\n");
    printf("  VIOLATION TYPES SORTED BY FREQUENCY\n");
    printf("===========================================\n");
    //print the viioaltion type names along with the counts
    char *violation_type_names[5] = {"Illegal Parking", "Over-speeding", "Red-light Jump", "Helmet/Seatbelt Infraction", "Others"};
    for (int i = 0; i < 5; i++) {
        printf("%s: %d\n", violation_type_names[indices[i]], violation_counts[indices[i]]);
    }

}


int violation_counts_1[5] = {0};
int repeat_counts[5] = {0};
void count_repeat_fractions(violations *ptr) {
    if (ptr == NULL) {
        return;
    }
    if (ptr->type_vio >= 0 && ptr->type_vio < 5) {
        violation_counts_1[ptr->type_vio]++;
        if (ptr->vh != NULL && ptr->vh->no_of_violations > 2) {
            repeat_counts[ptr->type_vio]++;
        }
    }
    count_repeat_fractions(ptr->left);
    count_repeat_fractions(ptr->right);
}


// 11
void sort_display_violation_types_by_repeat_offenders() {
    for (int i = 0; i < 5; i++) {
        violation_counts_1[i] = 0;
        repeat_counts[i] = 0;
    }
    
    count_repeat_fractions(root_violations);
    
    int indices[5] = {0, 1, 2, 3, 4};
    float fractions[5];
    
    for (int i = 0; i < 5; i++) {
        if (violation_counts_1[i] > 0) {
            fractions[i] = (float)repeat_counts[i] / violation_counts_1[i];
        } else {
            fractions[i] = 0.0f;
        }
    }
    
    for (int i = 0; i < 5 - 1; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (fractions[indices[i]] < fractions[indices[j]]) {
                int temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }
        }
    }
    
    printf("\n==================================================\n");
    printf(" VIOLATION TYPES RANKED BY REPEAT OFFENDER RATIO  \n");
    printf("==================================================\n");
    
    char *violation_type_names[5] = {
        "Illegal Parking", 
        "Over-speeding", 
        "Red-light Jump", 
        "Helmet/Seatbelt Infraction",
        "Others"
    };
    
    for (int i = 0; i < 5; i++) {
        int idx = indices[i];
        printf("%d. %-30s : %.2f%% (%d / %d violations)\n", 
               i + 1, 
               violation_type_names[idx], 
               fractions[idx] * 100.0f,
               repeat_counts[idx],
               violation_counts_1[idx]);
    }
    printf("--------------------------------------------------\n");
}


void heapify_locations(locations **arr,int n,int i,int(*cmp)(locations*,locations*)){
    int largest=i;
    int left=2*i+1;
    int right=2*i+2;
    if(left<n && cmp(arr[left],arr[largest])>0){
        largest=left;
    }
    if(right<n && cmp(arr[right],arr[largest])>0){
        largest=right;
    }
    if(largest!=i){
        locations *temp=arr[i];
        arr[i]=arr[largest];
        arr[largest]=temp;
        heapify_locations(arr,n,largest,cmp);
    }
}

void heap_sort_locations(locations **arr,int n,int(*cmp)(locations*,locations*)){
    for(int i=n/2-1;i>=0;i--){
        heapify_locations(arr,n,i,cmp);
    }
    for(int i=n-1;i>=0;i--){
        locations *temp=arr[0];
        arr[0]=arr[i];
        arr[i]=temp;
        heapify_locations(arr,i,0,cmp);
    }
}

int compare_location_key1(locations *a,locations *b){
    return b->no_of_violations-a->no_of_violations;
}

int compare_location_key2(locations *a,locations *b){
    return b->revenue_generated-a->revenue_generated;
}

void H_collect_locations(locations *ptr,locations **arr,int *n){
    if(ptr==NULL){
        return;
    }
    arr[*n]=ptr;
    (*n)++;
    H_collect_locations(ptr->left,arr,n);
    H_collect_locations(ptr->right,arr,n);
}


//9 
void sort_locations_by_revenue(){
    locations **arr=(locations**)malloc(sizeof(locations*)*1000);
    int n=0;
    locations *ptr=root_locations;
    int i=0;
    H_collect_locations(ptr,arr,&n);
    heap_sort_locations(arr,n,compare_location_key2);
    printf("\n===========================================\n");
    printf("  LOCATIONS SORTED BY REVENUE GENERATED\n");
    printf("===========================================\n");
    for(int i=0;i<n;i++){
       
        printf("Location ID: %d\n",arr[i]->location_id);
        printf("Area: %s\n",arr[i]->area);
        printf("Number of Violations: %d\n",arr[i]->no_of_violations);
        printf("Revenue Generated: %d\n",arr[i]->revenue_generated);
         printf("----------------------------------------\n");
    }
    free(arr);
}

//8
void sort_locations_by_violations(){
    locations **arr=(locations**)malloc(sizeof(locations*)*1000);
    int n=0;
    locations *ptr=root_locations;
    int i=0;
    H_collect_locations(ptr,arr,&n);
    heap_sort_locations(arr,n,compare_location_key1);

    for(int i=0;i<n;i++){
        printf("----------------------------------------\n");
        printf("Location ID: %d\n",arr[i]->location_id);
        printf("Area: %s\n",arr[i]->area);
        printf("Number of Violations: %d\n",arr[i]->no_of_violations);
        printf("Revenue Generated: %d\n\n",arr[i]->revenue_generated);
    }
    free(arr);
}

void H_list_violations_for_vehicle(char *reg_no, violations *ptr) {
    if (ptr == NULL) {
        return;
    }
    H_list_violations_for_vehicle(reg_no, ptr->left);
    if (ptr->vh != NULL && strcmp(ptr->vh->reg_no, reg_no) == 0) {
        printf("----------------------------------------\n");
        printf("Violation ID    : %d\n", ptr->violation_id);
        printf("Violation Type  : %d\n", ptr->type_vio);
        if (ptr->loc != NULL) {
            printf("Location        : %s (ID: %d)\n", ptr->loc->area, ptr->loc->location_id);
        } else {
            printf("Location        : Unknown\n");
        }
        printf("Date & Time     : %s\n", ptr->datetime);
        printf("Fine Amount     : %.2f\n", ptr->fine_amount);
        printf("Payment Status  : %s\n", ptr->ispaid ? "Paid" : "Unpaid");
    }
    H_list_violations_for_vehicle(reg_no, ptr->right);
}

//4

void find_vehicles_and_violations_by_owner(char *owner_name, vehicle *ptr) {
    if (ptr == NULL) {
        return;
    }
    find_vehicles_and_violations_by_owner(owner_name, ptr->left);
    if (strcmp(ptr->owner_name, owner_name) == 0) {
        printf("========================================\n");
        printf("Vehicle Registration Number: %s\n", ptr->reg_no);
        printf("Owner Name                 : %s\n", ptr->owner_name);
        printf("Phone Number               : %lld\n", ptr->phone_no);
        printf("Address                    : %s\n", ptr->address);
        printf("----------------------------------------\n");
        printf("Violations Committed:\n");
        H_list_violations_for_vehicle(ptr->reg_no, root_violations);
    }

    find_vehicles_and_violations_by_owner(owner_name, ptr->right);
}

//6
void H_collect_violations_range(violations *ptr, int v1, int v2, violations **arr, int *n) {
    if (ptr == NULL) {
        return;
    }
    if (ptr->violation_id >= v1) {
        H_collect_violations_range(ptr->left, v1, v2, arr, n);
    }
    if (ptr->violation_id >= v1 && ptr->violation_id <= v2) {
        arr[*n] = ptr;
        (*n)++;
    }
    if (ptr->violation_id <= v2) {
        H_collect_violations_range(ptr->right, v1, v2, arr, n);
    }
}

void display_violations_range_chronological(int v1, int v2) {
    violations **arr = (violations**)malloc(sizeof(violations*) * 1000);
    int n = 0;
    H_collect_violations_range(root_violations, v1, v2, arr, &n);

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (H_compare_dates(arr[i]->datetime, arr[j]->datetime) > 0) {
                violations *temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    char *type_names[5] = {"Illegal Parking", "Over-speeding", "Red-light Jump", "Helmet/Seatbelt Infraction", "Others"};

    printf("\n==================================================\n");
    printf(" VIOLATIONS BETWEEN ID %d AND %d (CHRONOLOGICAL)  \n", v1, v2);
    printf("==================================================\n");

    if (n == 0) {
        printf("No violations found in the given ID range.\n");
    }

    for (int i = 0; i < n; i++) {
        printf("----------------------------------------\n");
        printf("Violation ID    : %d\n", arr[i]->violation_id);
        printf("Violation Type  : %s\n", type_names[arr[i]->type_vio]);
        if (arr[i]->vh != NULL) {
            printf("Vehicle Reg No  : %s\n", arr[i]->vh->reg_no);
            printf("Owner Name      : %s\n", arr[i]->vh->owner_name);
        }
        if (arr[i]->loc != NULL) {
            printf("Location        : %s (ID: %d)\n", arr[i]->loc->area, arr[i]->loc->location_id);
        } else {
            printf("Location        : Unknown\n");
        }
        printf("Date & Time     : %s\n", arr[i]->datetime);
        printf("Fine Amount     : %.2f\n", arr[i]->fine_amount);
        printf("Payment Status  : %s\n", arr[i]->ispaid ? "Paid" : "Unpaid");
    }
    printf("--------------------------------------------------\n");
    free(arr);
}

//1.insert vehicle into tree
//2.report violation
//3.process payment
//4.find vehicle and violations by owner name
//5.find violations by location id
//6.display violations in a given date range (chronological)
//7.sort and display vehicles by unpaid violations
//8.sort and display locations by number of violations
//9.sort and display locations by revenue generated
//10.sort and display violation types by frequency
//11.sort and display violation types by repeat offenders
//12.find vehicles with violations above a threshold
//13.find pending violations for a vehicle
//14.sort and display vehicles by pending amount
//15.display all payments in reverse chronological order

void load_locations_file(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening %s\n", filename);
        return;
    }
    char area[60];
    int location_id;
    while (fscanf(file, "%59[^,],%d\n", area, &location_id) == 2) {
        locations *new_node = (locations*)malloc(sizeof(locations));
        new_node->location_id = location_id;
        strcpy(new_node->area, area);
        new_node->no_of_violations = 0;
        new_node->revenue_generated = 0;
        new_node->left = NULL;
        new_node->right = NULL;
        new_node->height = 1;
        root_locations = insert_locations(root_locations, new_node);
    }
    fclose(file);
}

void load_vehicles_file(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening %s\n", filename);
        return;
    }
    char reg_no[15];
    char owner_name[30];
    long long int phone_no;
    char address[100];
    int total_accrued, total_paid, pending, no_violations, no_unpaid;

    while (fscanf(file, "%14[^;];%29[^;];%lld;%99[^;];%d;%d;%d;%d;%d\n", 
                  reg_no, owner_name, &phone_no, address, 
                  &total_accrued, &total_paid, &pending, &no_violations, &no_unpaid) == 9) {
        
        vehicle *new_node = (vehicle*)malloc(sizeof(vehicle));
        strcpy(new_node->reg_no, reg_no);
        strcpy(new_node->owner_name, owner_name);
        new_node->phone_no = phone_no;
        new_node->address = (char*)malloc(strlen(address) + 1);
        strcpy(new_node->address, address);
        new_node->total_fines_accured = total_accrued;
        new_node->total_fines_paid = total_paid;
        new_node->pending_amount = pending;
        new_node->no_of_violations = no_violations;
        new_node->no_of_unpaid_violations = no_unpaid;
        new_node->left = NULL;
        new_node->right = NULL;
        new_node->height = 1;
        
        root_vehicles = insert_vehicles(root_vehicles, new_node);
    }
    fclose(file);
}

void print_locations(locations *ptr) {
    if (ptr == NULL) {
        return;
    }
    print_locations(ptr->left);
    printf("Location ID: %d, Area: %s\n", ptr->location_id, ptr->area);
    print_locations(ptr->right);
}


int main(){
    load_locations_file("locations.txt"); 
    load_vehicles_file("vehicles.txt");
    int choice;
    bool exit_system = false;
    while (!exit_system) {
        printf("\n========================================\n");
        printf(" TRAFFIC VIOLATION & FINE MANAGEMENT SYS\n");
        printf("========================================\n");
        printf("1. Report Violation\n");
        printf("2. Process Payment\n");
        printf("3. Find Vehicles and Violations by Owner\n");
        printf("4. Find Violations by Location ID\n");
        printf("5. Sort & Display Vehicles by Unpaid Violations\n");
        printf("6. Sort & Display Locations by Violations\n");
        printf("7. Sort & Display Locations by Violations\n");
        printf("8. Sort & Display Locations by Revenue\n");
        printf("9. Sort & Display Violation Types by Frequency\n");
        printf("10. Sort & Display Violation Types by Repeat Offenders\n");
        printf("11. Find Vehicles by Violation Threshold\n");
        printf("12. Find Pending Violations by Registration No\n");
        printf("13. Sort & Display Vehicles by Pending Amount\n");
        printf("14. Display Payment History (Reverse Chronological)\n");
        printf("15. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char reg_no[15], date[20];
                int violation_id, location_id, type_vio;
                printf("Enter Reg No: ");
                scanf("%s", reg_no);
                printf("Enter Violation ID: ");
                scanf("%d", &violation_id);
                printf("Enter Location ID: ");
                scanf("%d", &location_id);
                printf("Enter Violation Type (0-4): ");
                scanf("%d", &type_vio);
                printf("Enter Date & Time (HH:MM DD/MM/YYYY): ");
                scanf(" %[^\n]", date);
                report_violation(reg_no, violation_id, location_id, type_vio, date);
                break;
            }
            case 2: {
                int violation_id;
                float amount_paid;
                char payment_mode[20], date[11];
                printf("Enter Violation ID: ");
                scanf("%d", &violation_id);
                printf("Enter Amount Paid: ");
                scanf("%f", &amount_paid);
                printf("Enter Payment Mode: ");
                scanf("%s", payment_mode);
                printf("Enter Date (DD/MM/YYYY): ");
                scanf("%s", date);
                process_payment(violation_id, amount_paid, payment_mode, date);
                break;
            }
            case 3: {
                char owner_name[30];
                printf("Enter Owner Name: ");
                scanf(" %[^\n]", owner_name);
                find_vehicles_and_violations_by_owner(owner_name, root_vehicles);
                break;
            }
            case 4: {
                int loc_id;
                printf("Enter Location ID: ");
                scanf("%d", &loc_id);
                find_violations_by_location_id(loc_id, root_violations);
                break;
            }
            case 5:
                sort_n_display_vehicles_unpaid_violations();
                break;
            case 6: {
                int v1, v2;
                printf("Enter Violation ID Range (v1 v2): ");
                scanf("%d %d", &v1, &v2);
                display_violations_range_chronological(v1, v2);
                break;
            }
            case 7:
                sort_locations_by_violations();
                break;
            case 8:
                sort_locations_by_revenue();
                break;
            case 9:
                sort_display_violation_types_descending();
                break;
            case 10:
                sort_display_violation_types_by_repeat_offenders();
                break;
            case 11: {
                int threshold;
                printf("Enter Violation Threshold: ");
                scanf("%d", &threshold);
                find_vehicles_by_violation_threshold(threshold, root_vehicles);
                break;
            }
            case 12: {
                char reg_no[15];
                printf("Enter Registration Number: ");
                scanf("%s", reg_no);
                find_pending_violations_by_reg_no(reg_no, root_violations);
                break;
            }
            case 13:
                sort_display_vehicles_pending_amount();
                break;
            case 14:
                display_payment_reverse_chronological();
                break;
            case 15:
                exit_system = true;
                printf("Exiting system.....\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}