from fastapi import FastAPI, HTTPException
from pydantic import BaseModel

# Models definition
class LEDState(BaseModel):
    id: int
    state: bool

class ButtonState(BaseModel):
    id: int
    count: int


# FastAPI Rest
app = FastAPI()

@app.get("/")
def root():
    return {'Hello': 'World'}


