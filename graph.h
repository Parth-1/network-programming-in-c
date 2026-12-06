/*
Graph = Entire network.
Node = Router.
Interface = Port on a router (eth0, eth1, etc.).
Link = Cable connecting two router ports.
*/


#include "gluethread/glthread.h"
#define NODE_NAME_SIZE	16
#define IF_NAME_SIZE	16
#define MAX_INTF_PER_NODE	10
/*Forward Declarations*/
typedef struct node_ node_t; 
typedef struct link_ link_t;
typedef struct interface_ interface_t;
static inline node_t *get_nbr_node(interface_t *interface);
static inline int get_node_intf_available_slot(node_t *node);

typedef struct interface_ {
	char if_name [IF_NAME_SIZE];
	node_t *att_node;		//pointer to the node 
    link_t *link;			//edges
} interface_t;		//Interface is port on router i.e eth0

struct link_ {
	interface_t intf1;
	interface_t intf2; 
	unsigned int cost;
};
/*
Imagine a router called R1.
It has three network ports:
- eth0
- eth1
- eth2
*/
struct node_ {
	char node_name [NODE_NAME_SIZE]; 
	interface_t *intf[MAX_INTF_PER_NODE];
	glthread_t graph_glue;
};


typedef struct graph_{
	char topology_name [32]; 
	glthread_t node_list;
}graph_t;

static inline node_t * get_nbr_node(interface_t *interface){
	if (&interface->link->intf1!=interface){
		return interface->link->intf1.att_node;
	}
	return interface->link->intf2.att_node;
}

static inline int get_node_intf_available_slot(node_t *node)
{
    int i = 0;
    while (i < MAX_INTF_PER_NODE) {
        if (node->intf[i] == NULL) {
            return i;
        }
        i++;
    }
    return -1;
}