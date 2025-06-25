import json
import random
from collections import Counter

from utils.constants import LVLS

class InventoryManager:
    def __init__(self):
        pass

    def parse_inventory(self, data, inventory):
        """Parse inventory response from server
        Format: [ food 345 , sibur 3 , phiras 5 , ... , deraumere 0]
        """
        data = data.strip("[]")
        items = data.split(",")
        
        for elem in items:
            elem = elem.strip()
            if elem:
                parts = elem.split()
                if len(parts) >= 2:
                    try:
                        item_name = parts[0]
                        item_quantity = int(parts[1])
                        inventory[item_name] = item_quantity
                    except (ValueError, IndexError) as e:
                        print(f"Erreur parsing inventory: {elem} -> {e}")
                        continue

    def parse_shared_inventory(self, data, shared_inventory, client_num):
        """Update shared inventory with broadcast
        Args:
            data (str): broadcast from other player
        """
        client, _, inventory = data.split(";")
        shared_inventory[client_num] = inventory
        shared_inventory[client] = json.loads(inventory)
        c = Counter()

        for d in shared_inventory:
            if d == 'total':
                continue
            c.update(shared_inventory[d])
        shared_inventory['total'] = dict(c)
            
    def update_shared_inventory(self, shared_inventory, client_num, inventory):
        """Update shared inventory when we took new object
        """
        shared_inventory[client_num] = inventory
        c = Counter()

        for d in shared_inventory:
            if d == 'total':
                continue
            c.update(shared_inventory[d])
        shared_inventory['total'] = dict(c)

    def check_incantation(self, level, shared_inventory, to_search) -> bool:
        """Check if incantation is possible with the new object and the shared inventory

        Args:
            object (str): The name of the new objet we got

        Returns:
            bool: Incantation is possible or not
        """
        required_ressources = LVLS[level].copy()

        if "total" in shared_inventory:
            inventory = shared_inventory["total"].copy()
        if to_search in inventory:
            inventory[to_search] += 1
        else:
            inventory[to_search] = 1
        for k in required_ressources:
            if required_ressources[k] > inventory[k]:
                return False
        return True

    def search_good_ressources(self, level, shared_inventory):
        required_ressources = LVLS[level].copy()
        liste = []

        if "total" in shared_inventory:
            inventory = shared_inventory["total"].copy()
        else:
            inventory = {"food": 0, "linemate": 0, "deraumere": 0, "sibur": 0, "mendiane": 0, "phiras": 0, "thystame": 0}
        for k in required_ressources:
            if k not in inventory or required_ressources[k] > inventory[k]:
                liste.append(k)
        if liste == []:
            return "food"
        return random.choice(liste)
