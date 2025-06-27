import logging

def safe_cast(val, to_type: type):
    """a utils function that cast a value to a given type and exit the program
    if the cast fails.

    Args:
        val (_type_): the value to be cast
        to_type (type): the type of the cast

    Returns:
        type: the casted value 
    """
    try:
        return to_type(val)
    except:
        print(val)
        logging.CRITICAL("Safe cast failed")

def calculate_optimal_team_size(level: int, available_slots: int) -> int:
    """Calcule la taille optimale d'équipe selon le niveau
    
    Args:
        level (int): niveau actuel du joueur
        available_slots (int): slots disponibles sur le serveur
        
    Returns:
        int: taille optimale d'équipe
    """
    if level >= 6:
        return min(6, available_slots)
    elif level >= 4:
        return min(4, available_slots)
    elif level >= 2:
        return min(2, available_slots)
    else:
        return min(2, available_slots)

def should_prioritize_food(inventory: dict, level: int) -> bool:
    """Détermine si on doit prioriser la nourriture
    
    Args:
        inventory (dict): inventaire actuel
        level (int): niveau actuel
        
    Returns:
        bool: True si on doit prioriser la nourriture
    """
    food_amount = inventory.get("food", 0)
    
    if level >= 6:
        return food_amount < 60
    elif level >= 3:
        return food_amount < 50
    else:
        return food_amount < 40
