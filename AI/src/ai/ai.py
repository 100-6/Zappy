import json
import random

from utils.constants import LVLS
from client.inventory import InventoryManager
from client.communication import CommunicationManager
from client.vision import VisionManager

class IA:
    """The IA class encapsulates the intelligence of the player"""
    def __init__(self, name, client_id="1"):
        """The IA class encapsulates the intelligence of the player
        Args:
            name: team name
            client_id: client identifier
        """
        self.inventory = {"food": 0, "linemate": 0, "deraumere": 0, "sibur": 0, "mendiane": 0, "phiras": 0, "thystame": 0}
        self.look = ""
        self.broadcast = []
        self.commands_list = []
        self.step = -2
        self.data_to_write = ""
        self.level = 1
        self.run = 1
        self.useless_slot = 0
        self.shared_inventory = {}
        self.client_num = 0
        self.team = name
        self.new_object = False
        self.to_search = ""
        self.incantation = 0
        self.master_incantation = 0
        self.nb_player_incantation = 1
        self.direction = 9
        self.ready_for_incantation = 0
        self.clear_read = 0
        self.clear_broadcast = 0
        self.fork = 1
        self.startup_fork_needed = (int(client_id) == 1)
        self.max_clients_per_team = 6
        self.should_fork_next = False
        self.forks_created = 0
        self.inventory_manager = InventoryManager()
        self.communication_manager = CommunicationManager(name)
        self.vision_manager = VisionManager()

    def should_startup_fork(self) -> bool:
        """Détermine si on doit fork au démarrage pour compléter l'équipe à 6 joueurs"""
        total_players = 1 + self.forks_created
        can_fork = (self.startup_fork_needed and total_players < 6 and self.fork == 1)
        
        return can_fork

    def should_request_fork(self) -> bool:
        """Détermine si l'IA veut fork - DECISION SEULEMENT (pour plus tard dans le jeu)"""
        return (self.useless_slot > 0 and self.inventory.get("food", 0) > 50 and self.client_num < 6 and self.fork == 1 and not self.startup_fork_needed)

    def check_incantation(self) -> bool:
        return self.inventory_manager.check_incantation(self.level, self.shared_inventory, self.to_search)

    def search_good_ressources(self):
        return self.inventory_manager.search_good_ressources(self.level, self.shared_inventory)

    def parse_inventory(self, data):
        self.inventory_manager.parse_inventory(data, self.inventory)

    def parse_shared_inventory(self, data):
        self.inventory_manager.parse_shared_inventory(data, self.shared_inventory, self.client_num)
            
    def update_shared_inventory(self):
        self.inventory_manager.update_shared_inventory(self.shared_inventory, self.client_num, self.inventory)

    def parse_look(self, data: str, object: str) -> list:
        return self.vision_manager.parse_look(data, object)

    def parse_broadcast(self, message):
        self.communication_manager.parse_broadcast(message, self)

    def drop_object_incantation(self):
        if self.commands_list:
            return
        data = self.look.split(",")[0]
        while True:
            if len(data) == 0 or data[0].isalpha():
                break
            data = data[1:]
        data = data.split(" ")
        required_ressources = LVLS[self.level].copy()
        for k in required_ressources:
            for j in data:
                if j == k:
                    required_ressources[k] -= 1
        for k in required_ressources:
            if required_ressources[k] < 1:
                continue
            if k in self.inventory and self.inventory[k] != 0:
                self.commands_list = ["Set " + k + "\n"]
                self.commands_list.append("Look\n")
                self.inventory[k] -= 1
                return
        self.step = 7
        self.data_to_write = ""
        return

    def start_incantation(self):
        data = self.look.split(",")[0]
        
        while True:
            if len(data) == 0 or data[0].isalpha():
                break
            data = data[1:]
        data = data.split(" ")
        required_ressources = LVLS[self.level].copy()
        for k in required_ressources:
            for j in data:
                if j == k:
                    required_ressources[k] -= 1
        for k in required_ressources:
            if required_ressources[k] > 0:
                return
        self.data_to_write = "Incantation\n"
        self.commands_list = ["Incantation\n"]
        self.step += 1
        
    def algorithm(self):
        if self.step == -2:
            self.data_to_write = "Connect_nbr\n"
            self.step += 1
        elif self.step == -1:
            if self.should_startup_fork():
                self.should_fork_next = True
                self.data_to_write = "Fork\n"
            else:
                self.startup_fork_needed = False
                self.data_to_write = "Look\n"
            self.step += 1
        elif self.step == 0:
            if self.commands_list:
                self.data_to_write = self.commands_list[0]
                self.commands_list = self.commands_list[1:]
            else:
                if not self.startup_fork_needed:
                    if (not self.should_fork_next and 
                        self.should_request_fork() and 
                        random.randint(1, 100) <= 5):
                        self.data_to_write = "Connect_nbr\n"
                    else:
                        self.data_to_write = "Inventory\n"
                        self.step += 1
                else:
                    self.data_to_write = "Inventory\n"
                    self.step += 1
        elif self.step == 1:
            if self.new_object:
                if not self.check_incantation(): 
                    message = bytes(self.communication_manager.sxor(self.team, ("inventory" + str(self.client_num) + ";" + str(self.level) + ";" + str(json.dumps(self.inventory)))), "utf-8").hex()
                    self.data_to_write = "Broadcast " + message + "\n"
                else:
                    message = bytes(self.communication_manager.sxor(self.team, (str(self.client_num) + ";incantation;" + str(self.level))), "utf-8").hex()
                    self.data_to_write = "Broadcast " + message + "\n"
                    self.master_incantation = 1
                    self.step = 4
                    self.incantation = 1
                    self.new_object = False
                    return
                self.new_object = False
            else:
                self.step += 1
                self.algorithm()
                return
            self.step += 1
        elif self.step == 2:
            self.data_to_write = "Look\n"
            self.step += 1
        elif self.step == 3:
            if "food" in self.inventory and self.inventory["food"] < 45:
                self.commands_list = self.parse_look(self.look, "food")
                self.step = 0
            else:
                self.to_search = self.search_good_ressources()
                self.commands_list = self.parse_look(self.look, self.to_search)
                self.step = 0
        elif self.step == 4:
            if self.incantation == 0:
                data = bytes(self.communication_manager.sxor(self.team, str(self.client_num) + " on my way"), "utf-8").hex()
                self.data_to_write = "Broadcast " + data + "\n"
                self.incantation = 1
                return
            if self.master_incantation >= 6:
                self.step += 1
                return
            if self.master_incantation >= 1:
                pass
            elif self.commands_list and not self.ready_for_incantation:
                self.data_to_write = self.commands_list[0]
                self.commands_list = self.commands_list[1:]
                self.clear_broadcast = 1
                if not self.commands_list:
                    self.clear_read = 1
            elif self.ready_for_incantation and "Broadcast" in self.data_to_write:
                self.step += 1
            else:
                self.data_to_write = ""
        elif self.step == 5:
            self.clear_broadcast = 0
            self.data_to_write = "Look\n"
            self.step += 1
        elif self.step == 6:
            self.clear_broadcast = 0
            incantation_launched = False
            if self.master_incantation >= 6:
                old_step = self.step
                self.start_incantation()
                if self.step > old_step:
                    incantation_launched = True
            if not incantation_launched:
                self.drop_object_incantation()
                if self.commands_list:
                    self.data_to_write = self.commands_list[0]
                    self.commands_list = self.commands_list[1:]
                else:
                    self.data_to_write = "Inventory\n"
        elif self.step == 7:
            if self.master_incantation < 6:
                self.data_to_write = "Connect_nbr\n"
                return
            if self.commands_list:
                    self.data_to_write = self.commands_list[0]
                    self.commands_list = self.commands_list[1:]
            else:
                self.commands_list = ["Inventory\n"]
                self.commands_list = ["Look\n"]
        elif self.step == 8:
            self.data_to_write = ""
        elif self.step == 9:
            self.data_to_write = "Inventory\n"
            self.step += 1
        elif self.step == 10:
            message = bytes(self.communication_manager.sxor(self.team, ("inventory" + str(self.client_num) + ";" + str(self.level) + ";" + str(json.dumps(self.inventory)))), "utf-8").hex()
            self.data_to_write = "Broadcast " + message + "\n"
            self.step = 0
