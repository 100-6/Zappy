import socket
import logging
import selectors
import subprocess
import sys
import errno
from re import I

from utils.utils import safe_cast
from ai.ai import IA

class Client():
    """This class implements a client which use asyncio for non-blocking communication
    We could connect, interact with data, and interact with the server

    Args:
        socket (socket.socket): the socket which allows to communicate with the server
    """

    def __init__(self, hostname: str, port: str, team_name: str, client_id: str):
        """Client constructor

        Args:
            hostname (str): ip address of the server
            port (str): port of the server
            team_name (str): name of the team to connect
        """
        self.team = team_name
        self.hostname = hostname
        self.port = port
        self.client_num = 0
        self.data_width = 0
        self.data_height = 0
        self.socket = None
        self.selectors = selectors.DefaultSelector()
        self.just_log = 0
        self.logged = 0
        self.ia = IA(self.team, client_id)
        self.ia.client_num = int(client_id)
        self.client_num = int(client_id)
        self.I = 0
        self.fork_pending = False
        self.startup_phase = True

    def handle_fork_request(self):
        """Gère la demande de fork de l'IA"""
        if self.ia.should_fork_next and not self.fork_pending:
            self.fork_pending = True
            self.ia.should_fork_next = False
            
    def handle_fork_response(self, response: str):
        """Gère la réponse du serveur au fork"""
        if self.fork_pending:
            if response == "ok":
                self.ia.forks_created += 1
                self.launch_new_process()
                if self.startup_phase and self.ia.startup_fork_needed:
                    total_players = 1 + self.ia.forks_created
                    if total_players < 6:
                        self.ia.step = -2
                        self.ia.fork = 1
                    else:
                        self.ia.startup_fork_needed = False
                        self.startup_phase = False
            else:
                self.ia.startup_fork_needed = False
            self.fork_pending = False
            
    def launch_new_process(self):
        """Lance un nouveau processus après fork réussi"""
        try:
            subprocess.Popen(["python3", "src/main.py", "-p", self.port, "-n", self.team, "-H", self.hostname, "-i", str(self.client_num + 1)])
        except Exception as e:
            print(f"[ERROR] Client {self.client_num}: Error launching new process: {e}")
            
    def should_check_slots_for_fork(self) -> bool:
        """Détermine si on doit vérifier les slots avant de fork"""
        return (not self.fork_pending and 
                self.ia.should_request_fork() and
                self.ia.useless_slot == 0)

    def connect_to_server(self):
        """Initialise a socket which connects to the server
        We initialize the selectors to and be sure to receive the Welcome message
        """
        try:
            print(f"Connecting to {self.hostname}:{self.port}...")
            self.socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            self.socket.setblocking(False)
            result = self.socket.connect_ex((self.hostname, safe_cast(self.port, int)))
            
            if result != 0 and result != errno.EINPROGRESS:
                if result == errno.ECONNREFUSED:
                    print(f"Connection refused to {self.hostname}:{self.port}")
                    print("Server might not be running or wrong address/port")
                    sys.exit(1)
                else:
                    print(f"Connection error: {result}")
                    sys.exit(1)
            events = selectors.EVENT_READ | selectors.EVENT_WRITE
            self.selectors.register(self.socket, events)
            print(f"✅ Connected to {self.hostname}:{self.port}")
        except socket.gaierror as e:
            print(f"DNS resolution error: {e}")
            print(f"Check the hostname: {self.hostname}")
            sys.exit(1)
        except Exception as e:
            print(f"Unexpected connection error: {e}")
            sys.exit(1)

    def save_info(self, message, nb):
        """save start info
        """
        if nb == 1:
            self.ia.useless_slot = safe_cast(message, int)
            self.ia.data_to_write = ""
            self.just_log = 2
        else:
            message = message.split()
            self.data_width = safe_cast(message[0], int)
            self.data_height = safe_cast(message[1], int)
            self.ia.data_to_write = ""
            self.just_log = 3
            self.logged = 1
            self.ia.run = 1

    def launch_client(self):
        """Process the init data delivers by the server"""
        message = ""

        while True:
            event = self.selectors.select(timeout=None)
            for _, mask in event:
                if mask & selectors.EVENT_READ:
                    data = self.socket.recv(1024).decode("utf-8")
                    # print(f"[DEBUG] Received: {repr(data)}")
                    if data:
                        message += data
                    else:
                        self.selectors.unregister(self.socket)
                        self.socket.close()
                    tmp = message.split("\n")
                    for elem in tmp[:-1]:
                        if "dead" in elem:
                            print("Je suis mort, id : " , self.client_num)
                            exit(0)
                        if "WELCOME" in elem and self.logged == 0:
                            self.ia.data_to_write = (self.team + '\n')
                        elif self.just_log < 3:
                            if "message" in elem:
                                continue
                            self.save_info(elem, self.just_log)
                            if self.just_log == 3:
                                print(f"[DEBUG] Client {self.client_num}: Initial setup completed, but staying in startup phase for forking")
                        elif  "Elevation underway" in elem:
                            self.ia.step = 8
                        elif "Current level:" in elem:
                            self.ia.level = int(''.join(filter(str.isdigit, elem)))
                            if self.ia.level == 8:
                                exit(0)
                            print(elem)
                            self.ia.step = 9
                            self.ia.new_object = False
                            self.ia.to_search = ""
                            self.ia.incantation = 0
                            self.ia.master_incantation = 0
                            self.ia.nb_player_incantation = 1
                            self.ia.direction = 9
                            self.ia.ready_for_incantation = 0
                            self.ia.clear_read = 0
                            self.ia.clear_broadcast = 0
                            self.ia.data_to_write = 0
                        elif self.just_log >= 3 and "message" in elem:
                            if self.ia.clear_read == 1:
                                self.ia.clear_read = 0
                                message = message.split("\n")[-1]
                                continue
                            self.ia.broadcast = elem
                            self.ia.parse_broadcast(elem)
                            message = message.split("\n")[-1]
                            continue
                        elif self.ia.data_to_write == "Fork\n" and elem in ["ok", "ko"]:
                            self.handle_fork_response(elem)
                        elif "Take" in self.ia.data_to_write and "food" not in self.ia.data_to_write and elem == "ok":
                            self.ia.update_shared_inventory()
                            self.ia.new_object = True
                        elif self.ia.data_to_write == "Inventory\n":
                            try:
                                self.ia.parse_inventory(elem)
                            except ValueError:
                                print("Error ", elem)
                                pass
                        elif self.ia.data_to_write == "Look\n":
                            self.ia.look = elem
                        elif self.ia.data_to_write == "Connect_nbr\n":
                            self.ia.useless_slot = int(elem)
                            if self.startup_phase and self.client_num == 1:
                                if self.ia.forks_created < 5:
                                    if self.ia.step > -1:
                                        self.ia.step = -1
                                        self.ia.startup_fork_needed = True
                                else:
                                    self.ia.startup_fork_needed = False
                                    self.startup_phase = False
                            elif self.startup_phase and self.client_num > 1:
                                self.ia.startup_fork_needed = False
                                self.startup_phase = False
                        message = message.split("\n")[-1]
                        self.ia.run = 1
                if mask & selectors.EVENT_WRITE:
                    if self.logged and self.ia.run == 1:
                        self.ia.algorithm()
                        self.handle_fork_request()
                    if self.ia.data_to_write and self.ia.run != 0:
                        self.I += 1
                        if self.ia.data_to_write == (self.team + '\n') and self.logged == 0:
                            self.just_log = 1
                        self.socket.send(self.ia.data_to_write.encode())
                        self.ia.run = 0

    def close(self):
        """close the client
        """
        self.selectors.unregister(self.socket)
        self.socket.close()

    def check_available_slots(self):
        """Check if the server have a slot available, else shutdown the client
        """
        if self.client_num < 0:
            logging.INFO("The server does not have available slots")
