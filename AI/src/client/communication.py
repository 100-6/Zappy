from itertools import cycle

class CommunicationManager:
    def __init__(self, team_name):
        self.team = team_name

    def sxor(self, s1: str, s2: str):
        """Xor two strings"""    
        return ''.join(chr(ord(c)^ord(k)) for c,k in zip(s2, cycle(s1)))

    def parse_broadcast(self, message, ia_instance):
        direction = int(message[8])
        message = self.sxor(self.team, bytes.fromhex(message[11:]).decode("utf-8"))

        if "inventory" in message:
            ia_instance.inventory_manager.parse_shared_inventory(message[9:], ia_instance.shared_inventory, ia_instance.client_num)
        if "incantation" in message:
            if ia_instance.clear_broadcast == 1:
                ia_instance.clear_broadcast = 0
                return
            if ia_instance.master_incantation >= 1 and int(message.split(";")[0]) > ia_instance.client_num:
                ia_instance.master_incantation = 0
                ia_instance.incantation = 0
                ia_instance.step = 0
                return
            if ia_instance.step > -1 and ia_instance.step < 4 and ia_instance.inventory["food"] > 35:
                ia_instance.step = 4
                ia_instance.commands_list = []
            if ia_instance.incantation == 1:
                ia_instance.commands_list = self.go_to_broadcast(direction, ia_instance)
        if "on my way" in message and ia_instance.master_incantation >= 1:
            ia_instance.nb_player_incantation += 1
        if "ready" in message and ia_instance.master_incantation >= 1:
            ia_instance.master_incantation += 1
    
    def go_to_broadcast(self, direction: int, ia_instance) -> list:
        res = []

        if ia_instance.ready_for_incantation == 1 or ia_instance.commands_list:
            return
        if (direction == 0):
            message = bytes(self.sxor(self.team, ("ready")), "utf-8").hex()
            ia_instance.data_to_write = "Broadcast " + message + "\n"
            ia_instance.direction = 0
            ia_instance.ready_for_incantation = 1
            return []
        if (direction in (2, 1, 8)):
            res.append("Forward\n")
        elif (direction in (5, 6, 7)):
            res.append("Right\n")  
        else:
            res.append("Left\n")
        return res
