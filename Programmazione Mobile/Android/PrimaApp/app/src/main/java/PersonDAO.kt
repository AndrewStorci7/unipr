import androidx.room.Dao
import androidx.room.Delete
import androidx.room.Insert
import androidx.room.Query
import androidx.room.Update

@Dao
interface PersonDAO {
    @Query("SELECT 8 FROM people")
    fun getAll(): Array<Person>

    @Insert
    fun insert(vararg p: Person)

    @Update
    fun update(p: Person)

    @Delete
    fun delete(p: Person)

    @Query("SELECT * FROM people WHERE surname = :lastname")
    fun getFromSurname(lastname: String): Array<Person>
}